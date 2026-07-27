#include <math.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

int main(void) {

    int fifth[10] = {0};
    for (int i = 0; i < 10; i++) fifth[i] = pow(i, 5);

#ifdef DEBUG
    for (int i = 0; i < 10; i++) printf("fifth[%d]: %d\n", i, fifth[i]);
#endif

    int acc = 0;

    int i = 0;
    int limit = 10;
    for (int j = 0; j < 6; j++) {
        while (i < limit) {

            int sum = 0;
            int k = i;
            while (k > 0) {
                sum += fifth[k % 10];
                k /= 10;
            }

            if (sum == i && i > 1) {
#ifdef DEBUG
                printf("i: %d, ", i);
                printf("sum of fifth power of digits: %d\n", sum);
                printf("\n");
#endif

                acc += i;
            }

            if (sum >= limit) {

                int temp = i;

                bool jumped = false;
                for (int m = 10; m < limit; m *= 10) {
                    if (i % m > 0) {
                        i = (i / m + 1) * m;
                        jumped = true;
                        break;
                    }
                }
                if (jumped) {
                    assert(i > temp);
                    continue;
                }

                break;

            }

            i++;
        }
        i = limit;
        limit *= 10; // 1000

    }

    printf("acc: %d\n", acc);
}
