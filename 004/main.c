#include <stdio.h>
#include <math.h>

int nth_digit(int prod, int n) {
    // n = 0 -> 1s digit
    // n = 1 -> 10s digit
    // ...
    int div = 1; // 10^n
    for (int i = 0; i < n + 1; i++) div *= 10;
    return (prod % div) / (div / 10);
}

int main(void) {
    int max = 0;

    for (int i = 999; i >= 100; i--) {

        if (i * 999 < max) break;

        for (int j = 999; j >= i; j--) {
            int prod = i * j;

            // assumption: the product has 6 digits
            if (prod < 100000) break;

            if (nth_digit(prod, 5) != nth_digit(prod, 0)) continue;
            if (nth_digit(prod, 4) != nth_digit(prod, 1)) continue;
            if (nth_digit(prod, 3) != nth_digit(prod, 2)) continue;

            if (prod > max) max = prod;
        }
    }

    if (max == 0) {
        printf("error\n");
        return 1;
    }

    printf("%d\n", max);
    return 0;
}

