#include <stdio.h>

// #define TARGET 13195
// #define PLIM 114 // sqrt of target
#define TARGET 600851475143
#define PLIM 775146 // sqrt of target


void print_flags_debug(int *arr, int arrlen) {
    printf("[ ");
    for (int i = 0; i < arrlen - 1; i++) {
        printf("%d, ", arr[i]);
    }
    printf("%d ", arr[arrlen - 1]);
    printf("]\n");
}

// find the largest prime factor of the number 600851475143?
int main(void) {
    // flags[i] == 0 -> i is prime
    // flags[i] == 1 -> i is not prime
    int flags[PLIM + 1] = {0};
    flags[0] = 1; // setting non-prime
    flags[1] = 1;

    int flagslen = sizeof(flags) / sizeof(flags[0]);

    for (int i = 0; i * i < flagslen; i++) {
        if (flags[i] == 1) continue;

        // i is the next prime
        // set all multiples of i, starting from i², to not prime
        for (int j = i * i; j < flagslen; j += i) flags[j] = 1;
    }

    for (int i = flagslen - 1; i > 0; i--) {
        if (flags[i] == 0 && TARGET % i == 0) {
            printf("%d\n", i);
            break;
        }
    }

    return 0;
}
