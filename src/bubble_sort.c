#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "lablib.h"

typedef int (*cmp_cb) (int a, int b);

/*
A concise way to implement a signum (sgn) or comparison function. 
It returns an integer based on the relationship between a and b

If a > b: The first part (a > b) is 1, and the second part (a < b) is 0.

    Result: 1 - 0 = 1.

If a < b: The first part (a > b) is 0, and the second part (a < b) is 1.

    Result: 0 - 1 = -1.

If a == b: Both parts are 0.

    Result: 0 - 0 = 0. 
*/
int sorted(int a, int b) {
    return (a > b) - (a < b);
}

// The reverse of the sorted function
int reversed(int a, int b) {
    return (a < b) - (a > b);
}

// order by modulo, ZeroDivisionError check first
int modulo_order(int a, int b) {
    return (a == 0 || b == 0) ? 0 : a % b;
}

// O(n^2) sorting algorithm
int *bubble_sort(int *number_list, int count, cmp_cb cmp) {
    int temp = 0;
    int *swap_list = malloc(count * sizeof(int));

    if (!swap_list) exit_app("failed to init target list");

    memcpy(swap_list, number_list, count * sizeof(int));

    for (int i = 0; i < count; i++) {
        for (int y = 0; y < count - 1; y++) {
            if (cmp(swap_list[y], swap_list[y + 1]) > 0) {
                temp = swap_list[y + 1];
                swap_list[y + 1] = swap_list[y];
                swap_list[y] = temp;
            }
        }
    }

    return swap_list;
}

// confirm sorting comparisson worked
void test_sort(int *number_list, int count, cmp_cb cmp) {
    int *sorted_list = bubble_sort(number_list, count, cmp);

    if (!sorted_list) exit_app("failed to sort list");

    for (int i=0; i < count; i++) {
        printf("%d ", sorted_list[i]);
    }
    printf("\n");

    free(sorted_list);
}

int main (int argc, char *argv[]) {
    if (argc < 2) exit_app("Usage: bubble_sort 3 7 9 1 4");

    int count = argc - 1;

    int *number_list = malloc(count * sizeof(int));
    for (int i=0; i < count; i++) {
        number_list[i] = atoi(argv[i + 1]);
    }

    test_sort(number_list, count, sorted);
    test_sort(number_list, count, reversed);
    test_sort(number_list, count, modulo_order);

    free(number_list);
    
    return 0;
}