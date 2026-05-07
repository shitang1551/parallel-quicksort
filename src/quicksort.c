#include "quicksort.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#define MIN_ARRAY_SIZE 10000  /* 创建新线程的最小数组大小 */

/* 分割函数 - 返回分割点 */
int partition(double *arr, int left, int right) {
    double pivot = arr[right];
    int i = left - 1;
    
    for (int j = left; j < right; j++) {
        if (arr[j] < pivot) {
            i++;
            /* 交换 */
            double temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    /* 将pivot放在正确位置 */
    double temp = arr[i + 1];
    arr[i + 1] = arr[right];
    arr[right] = temp;
    
    return i + 1;
}

/* 单线程快速排序 */
void quicksort_single(double *arr, int left, int right) {
    if (left < right) {
        int pi = partition(arr, left, right);
        quicksort_single(arr, left, pi - 1);
        quicksort_single(arr, pi + 1, right);
    }
}

/* 并行快速排序 */
void *parallel_quicksort(void *args) {
    sort_args_t *params = (sort_args_t *)args;
    
    if (params->left < params->right) {
        /* 分割 */
        int pi = partition(params->arr, params->left, params->right);
        
        /* 左子序列大小 */
        size_t left_size = pi - params->left;
        
        /* 右子序列大小 */
        size_t right_size = params->right - pi;
        
        /* 决定是否创建新线程 */
        /* 条件：1. 子序列足够大 2. 还有可用线程 */
        if (left_size > MIN_ARRAY_SIZE && params->current_threads < params->max_threads) {
            /* 为左子序列创建新线程 */
            pthread_t left_thread;
            sort_args_t left_args;
            
            left_args.arr = params->arr;
            left_args.left = params->left;
            left_args.right = pi - 1;
            left_args.max_threads = params->max_threads;
            left_args.current_threads = params->current_threads + 1;
            
            /* 创建线程 */
            pthread_create(&left_thread, NULL, parallel_quicksort, &left_args);
            
            /* 当前线程处理右子序列 */
            sort_args_t right_args;
            right_args.arr = params->arr;
            right_args.left = pi + 1;
            right_args.right = params->right;
            right_args.max_threads = params->max_threads;
            right_args.current_threads = params->current_threads + 1;
            
            parallel_quicksort(&right_args);
            
            /* 等待左子序列线程完成 */
            pthread_join(left_thread, NULL);
        } else {
            /* 直接递归处理 */
            if (left_size > 0) {
                sort_args_t left_args;
                left_args.arr = params->arr;
                left_args.left = params->left;
                left_args.right = pi - 1;
                left_args.max_threads = params->max_threads;
                left_args.current_threads = params->current_threads;
                parallel_quicksort(&left_args);
            }
            
            if (right_size > 0) {
                sort_args_t right_args;
                right_args.arr = params->arr;
                right_args.left = pi + 1;
                right_args.right = params->right;
                right_args.max_threads = params->max_threads;
                right_args.current_threads = params->current_threads;
                parallel_quicksort(&right_args);
            }
        }
    }
    
    return NULL;
}
