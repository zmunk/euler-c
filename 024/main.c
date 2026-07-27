#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// calculate 9!
//
// divide 1000000 / 9! assign to i
// assign remainder to n
//
// take ith value in array [0, 1, 2, ... 9]
// mark it used
//
// divide n / 8! assign to i, assign remainder to n
//
// take ith value in array [0, 1, 2, ... 9] skipping used values
// mark it used
//
// divide n / 7! assign to i, assign remainder to n
// 
// ...

int main(void) {
    int n = 1000000 - 1;

    int perms = 1; // 9!
    for (int i = 1; i <= 9; i++) perms *= i; 
    int8_t digits[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (int i = 9; i >= 0; i--) {

#ifdef DEBUG

        printf("%d! = %d\n", i, perms);
        printf("%d / %d = %d rem %d\n", n, perms, n / perms, n % perms);

        printf("Digits: ");
        for (int j = 0; j < 10; j++) {
            if (digits[j] == -1) printf("* ");
            else printf("%d ", digits[j]);
        }
        printf("\n");

#endif

        int digit_index = n / perms;
        int ind = 0;
        int d = 0;
        while (d < digit_index) {
            while (digits[ind] == -1) ind++;
            ind++;
            d++;
        }
        while (digits[ind] == -1) ind++;

        assert(ind < 10);

#ifdef DEBUG
        printf("%d-th remaining digit: %d\n", digit_index, digits[ind]);
        printf("\n");
#else
        printf("%d", digits[ind]);
#endif
        digits[ind] = -1;
        n %= perms;
        perms /= i;
    }

#ifndef DEBUG
    printf("\n");
#endif
}
