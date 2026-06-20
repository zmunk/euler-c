#include <stdio.h>

void print_acc(int acc[], int acclen) {
    printf("acc: ");
    int in_prefix = 1;
    for (int i = acclen - 1; i >= 0; i--) {

        // skip prefix 0s
        if (in_prefix) {
            if (acc[i] == 0) {
                continue;
            } else {
                in_prefix = 0;
            }
        }

        printf("%d", acc[i]);
    }
    printf("\n");
}

void print_acc_debug(int *arr, int arrlen) {
    printf("[ ");
    for (int i = 0; i < arrlen - 1; i++) {
        printf("%d, ", arr[i]);
    }
    printf("%d ", arr[arrlen - 1]);

    printf("]\n");
}

int main(void) {
    unsigned long int a = 1;
    unsigned long int b = 1;

    unsigned long int t;

    int acc[7] = {0};
    int acclen = sizeof(acc) / sizeof(acc[0]);

    while (1) {
        t = a;
        a += b;
        b = t;

        if (t > 4000000) {
            break;
        }

        if (t % 2 == 1) {
            continue;
        }

#ifdef DEBUG
        printf("t: %lu\n", t);
        print_acc_debug(acc, acclen);
#endif

        int carry = 0;
        for (int i = 0; i < acclen; i++) {
            int res = acc[i] + carry + t % 10;
            acc[i] = res % 10;
            carry = res / 10;
            t /= 10;

#ifdef DEBUG
            printf("acc[%d] : %d\n", i, acc[i]);
            printf("t: %lu\n", t);
#endif

            if (t == 0 && carry == 0) {
                break;
            }
        }

        if (t > 0) {
            printf("Error\n");
            return 1;
        }

#ifdef DEBUG
        print_acc(acc, acclen);
#endif
    }

    print_acc(acc, acclen);
    return 0;
}

