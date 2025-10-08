#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void swap(void *a, void *b, size_t size) {
    
    if (a == NULL || b == NULL) {
        fprintf(stderr, "Error: NULL pointer passed to swap().\n");
        exit(EXIT_FAILURE);
    }

    void *temp = malloc(size);
    if (temp == NULL) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
    free(temp);
}

void bubble_sort(void *array, size_t count, size_t size, int (*cmp)(const void *, const void *)) {
    if (array == NULL) {
        fprintf(stderr, "Error: NULL array pointer passed to bubble_sort().\n");
        return;
    }
    if (cmp == NULL) {
        fprintf(stderr, "Error: NULL comparator function passed to bubble_sort().\n");
        return;
    }
    if (count < 2) {
        return;
    }
    char *arr = (char *)array;

    for (size_t i = 0; i < count - 1; i++) {
        for (size_t j = 0; j < count - i - 1; j++) {
            void *a = arr + j * size;
            void *b = arr + (j + 1) * size;

            if (cmp(a, b) > 0) {
                swap(a, b, size);
            }
        }
    }
}

//comparator functions
int compare_int_asc(const void *a, const void *b) {
    int int_a = *(const int *)a;
    int int_b = *(const int *)b;
    return int_a - int_b;
}
int compare_double_desc(const void *a, const void *b) {
    double da = *(const double *)a;
    double db = *(const double *)b;
    if (da < db) return 1;
    if (da > db) return -1;
    return 0;
}
int compare_char_asc(const void *a, const void *b) {
    char ca = *(const char *)a;
    char cb = *(const char *)b;
    return (ca - cb);
}
int compare_float_asc(const void *a, const void *b) {
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}
int compare_long_desc(const void *a, const void *b) {
    long la = *(const long *)a;
    long lb = *(const long *)b;
    if (la < lb) return 1;
    if (la > lb) return -1;
    return 0;
}

int main(void) {
    // --- Integers ---
    int arr_int[] = {5, 2, 9, 1, 5, 6};
    size_t count_int = sizeof(arr_int) / sizeof(arr_int[0]);
    bubble_sort(arr_int, count_int, sizeof(int), compare_int_asc);
    printf("Sorted ints (asc): ");
    for (size_t i = 0; i < count_int; i++) printf("%d ", arr_int[i]);
    printf("\n");

    // --- Doubles ---
    double arr_double[] = {3.5, 2.2, 9.8, 1.1, 5.6, 6.3};
    size_t count_double = sizeof(arr_double) / sizeof(arr_double[0]);
    bubble_sort(arr_double, count_double, sizeof(double), compare_double_desc);
    printf("Sorted doubles (desc): ");
    for (size_t i = 0; i < count_double; i++) printf("%.1f ", arr_double[i]);
    printf("\n");

    // --- Floats ---
    float arr_float[] = {1.2f, 3.4f, 0.5f, 2.9f};
    size_t count_float = sizeof(arr_float) / sizeof(arr_float[0]);
    bubble_sort(arr_float, count_float, sizeof(float), compare_float_asc);
    printf("Sorted floats (asc): ");
    for (size_t i = 0; i < count_float; i++) printf("%.1f ", arr_float[i]);
    printf("\n");

    // --- Longs ---
    long arr_long[] = {100000L, 5000L, 20000L, 3000L};
    size_t count_long = sizeof(arr_long) / sizeof(arr_long[0]);
    bubble_sort(arr_long, count_long, sizeof(long), compare_long_desc);
    printf("Sorted longs (desc): ");
    for (size_t i = 0; i < count_long; i++) printf("%ld ", arr_long[i]);
    printf("\n");

    // --- Characters ---
    char arr_char[] = {'e', 'a', 'd', 'c', 'b'};
    size_t count_char = sizeof(arr_char) / sizeof(arr_char[0]);
    bubble_sort(arr_char, count_char, sizeof(char), compare_char_asc);
    printf("Sorted chars (asc): ");
    for (size_t i = 0; i < count_char; i++) printf("%c ", arr_char[i]);
    printf("\n");

    return 0;
}