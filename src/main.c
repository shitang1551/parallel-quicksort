#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "quicksort.h"

#define ARRAY_SIZE 20000000  /* 2000万个元素 */

/* 随机数生成 */
void generate_random_array(double *arr, size_t size) {
    srand(time(NULL));
    for (size_t i = 0; i < size; i++) {
        arr[i] = (double)rand() / RAND_MAX * 1000.0;
    }
}

/* 验证数组是否已排序 */
int verify_sorted(double *arr, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

/* 获取当前时间（毫秒） */
double get_time_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

/* 复制数组 */
void copy_array(double *src, double *dst, size_t size) {
    memcpy(dst, src, size * sizeof(double));
}

int main() {
    printf("====================================\n");
    printf("并行快速排序性能测试\n");
    printf("====================================\n");
    printf("数组大小: %d 个元素\n", ARRAY_SIZE);
    printf("====================================\n\n");
    
    /* 分配原始数组和工作副本 */
    double *original = (double *)malloc(ARRAY_SIZE * sizeof(double));
    if (!original) {
        fprintf(stderr, "内存分配失败\n");
        return 1;
    }
    
    /* 生成随机数组 */
    printf("生成随机数组...");
    fflush(stdout);
    generate_random_array(original, ARRAY_SIZE);
    printf(" 完成\n\n");
    
    /* 性能测试 */
    double times[5] = {0};  /* times[0]未使用, times[1-4]分别是1-4线程的时间 */
    
    for (int num_threads = 1; num_threads <= 4; num_threads++) {
        /* 创建数组副本 */
        double *arr = (double *)malloc(ARRAY_SIZE * sizeof(double));
        if (!arr) {
            fprintf(stderr, "内存分配失败\n");
            return 1;
        }
        
        copy_array(original, arr, ARRAY_SIZE);
        
        /* 排序前时间 */
        double start_time = get_time_ms();
        
        /* 执行并行排序 */
        sort_args_t args;
        args.arr = arr;
        args.left = 0;
        args.right = ARRAY_SIZE - 1;
        args.max_threads = num_threads;
        args.current_threads = 1;
        
        parallel_quicksort(&args);
        
        /* 排序后时间 */
        double end_time = get_time_ms();
        times[num_threads] = end_time - start_time;
        
        /* 验证排序结果 */
        int is_sorted = verify_sorted(arr, ARRAY_SIZE);
        
        printf("线程数: %d\n", num_threads);
        printf("  执行时间: %.3f ms\n", times[num_threads]);
        printf("  排序验证: %s\n", is_sorted ? "✓ 正确" : "✗ 错误");
        
        if (num_threads > 1) {
            double speedup = times[1] / times[num_threads];
            printf("  加速比: %.2f×\n", speedup);
        }
        printf("\n");
        
        free(arr);
    }
    
    /* 性能总结 */
    printf("====================================\n");
    printf("性能总结\n");
    printf("====================================\n");
    printf("1线程:  %.3f ms (基准)\n", times[1]);
    printf("2线程:  %.3f ms (加速比: %.2f×)\n", times[2], times[1] / times[2]);
    printf("3线程:  %.3f ms (加速比: %.2f×)\n", times[3], times[1] / times[3]);
    printf("4线程:  %.3f ms (加速比: %.2f×)\n", times[4], times[1] / times[4]);
    printf("====================================\n");
    
    free(original);
    return 0;
}
