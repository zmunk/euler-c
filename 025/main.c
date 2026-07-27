#include <stdio.h>
#include <math.h>

int main(void) {

    int a = 1;
    int b = 1;

    for (int i = 0; i < 10; i++) {
        int tmp = a;
        a += b;
        b = tmp;
    }

    float phi = 1.618033988749;
    int h = 0;

    int index = 13;
    while (1) {
        a = (int)(a * phi);
        while (a > 1000000) {
            a /= 10;
            h++;
        }
        int num_digits = (int)log10(a) + 1 + h;

#ifdef DEBUG
        printf("a: %d, [%d], index: %d\n", a, num_digits, index);
#endif

        if (num_digits == 1000) break;

        index++;
    }
    printf("index: %d\n", index);
}
