#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int main(void) {
    int max = 0;
    int startmax = 0;
    for (int i = 0; i < 1000000; i++) {
        long int d = i;
        int count = 1;

        while (d > 1) {
            while (d % 2 == 0) {
                d /= 2;
                count += 1;
            }
            if (d == 1) break;
            assert(d < LONG_MAX - (d + 1) / 2);
            d += (d + 1) / 2;
            count += 2;
        }
        if (count > max) {
            max = count;
            startmax = i;
        }
    }
    printf("%d\n", startmax);
}
