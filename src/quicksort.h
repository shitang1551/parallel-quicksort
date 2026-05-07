#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <stddef.h>

/* 排序参数结构体 */
typedef struct {
    double *arr;           /* 数组指针 */
    size_t left;           /* 左边界索引 */
    size_t right;          /* 右边界索引 */
    int max_threads;       /* 最大可用线程数 */
    int current_threads;   /* 当前已使用线程数 */
} sort_args_t;

/* 并行快速排序函数 */
void *parallel_quicksort(void *args);

/* 单线程快速排序函数 */
void quicksort_single(double *arr, int left, int right);

/* 分割函数 */
int partition(double *arr, int left, int right);

#endif
