#include <stdio.h>
#include <stdbool.h>

#define ACC_LEN 16
#define MAX_PROD_LEN 12
#define MAX_FACTOR_LEN 6

// usage: print_number(arr, sizeof(arr) / sizeof(arr[0]));
void print_number(int *arr, int arrlen) {
    bool skip = true; // skip initial zeros
    for (int i = arrlen - 1; i >= 0; i--) {
        if (skip) {
            if (arr[i] == 0) {
                continue;
            } else {
                skip = false;
            }
        }
        printf("%d", arr[i]);
    }
}

void print_number_debug(int *arr, int arrlen) {
    printf("[ ");
    for (int i = 0; i < arrlen - 1; i++) {
        printf("%d, ", arr[i]);
    }
    printf("%d ", arr[arrlen - 1]);

    printf("]\n");
}

int multiply(int x[], int xlen, int y[], int ylen, int prod[], int prodlen) {

    for (int d = 0; d <= xlen + ylen; d++) {

        for (int i = 0; i <= d; i++) {
            if (i >= xlen) { break; }
            int j = d - i;
            if (j >= ylen) { continue; }

            int res = x[i] * y[j];

            int e = d;

            while (res > 0) {

                if (e >= prodlen) {
                    printf("%d >= %d\n", e, prodlen);
                    return 1;
                }

                res += prod[e];
                prod[e] = res % 10;
                e += 1;
                res /= 10;
            }

        }
    }

    return 0;
}

int square(int x[], int xlen, int prod[], int prodlen) {
    return multiply(x, xlen, x, xlen, prod, prodlen);
}

// GOAL: find the sum of all the odd square numbers x² where 1 <= x <= 176000
int main(void) {

    int acc[ACC_LEN] = {0};

    int x[MAX_FACTOR_LEN] = {0};
    int xlen = 1;

    int x_init = 1;
    int x_max = 176000;
    int x_inc = 2;

    x[0] = x_init - x_inc;

    for (int i = x_init; i <= x_max; i += x_inc) {

        x[0] += x_inc;

        // -- increment x by 2 --
        for (int d = 0; d < xlen; d++) {
            if (x[d] < 10) { break; }

            if (d == xlen - 1) {
                xlen += 1;
                if (xlen > MAX_FACTOR_LEN) {
                    printf("%d = %d\n", xlen, MAX_FACTOR_LEN);
                    return 1;
                }

            }

            x[d + 1] += x[d] / 10;
            x[d] %= 10;
        }
        // --

#ifdef DEBUG
        printf("x: ");
        print_number(x, xlen);
        printf("\n");
#endif

        // -- square x --
        int sq[MAX_PROD_LEN] = {0};
        int sqlen = xlen * 2;
        square(x, xlen, sq, sqlen);

        if (sqlen > ACC_LEN) {
            printf("error [1]\n");
            return 1;
        }
        // --

#ifdef DEBUG
        // -- print '{x}² = {x * x}'
        print_number(x, xlen);
        printf("² = ");
        print_number(sq, sqlen);
        printf("\n");
#endif
        // --

        // -- add sq to acc --
        int carry = 0;
        for (int j = 0; j < ACC_LEN; j++) {

            if (j < sqlen) {
                acc[j] += sq[j];
            } else if (carry == 0) {
                break;
            }

            acc[j] += carry;

            carry = acc[j] / 10;
            acc[j] %= 10;
        }

        if (carry > 0) {
            printf("error [5]\n");
            printf("  carry: %d\n", carry);
            printf("  ACC_LEN: %d\n", ACC_LEN);
            printf("  ACC_LEN is insufficent\n");
            return 1;
        }
        // --

#ifdef DEBUG
        // -- print: 'acc: 000000000084 [ 4, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 ]'
        // printf("sqlen: %d\n", sqlen);
        // printf("acc: ");
        // print_number(acc, ACC_LEN);
        // printf(" ");
        // print_number_debug(acc, ACC_LEN);
        // --
#endif

    }

    // correct answer: 908629333304000
    printf("result: ");
    print_number(acc, ACC_LEN);
    printf("\n");

    return 0;
}


