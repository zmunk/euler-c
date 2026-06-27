#include <stdio.h>

int main(void) {
    for (int a = 1; a < 500; a++) {
        if (1000 * (500 - a) % (1000 - a) == 0) {
            int b = 1000 * (500 - a) / (1000 - a);
            int c = 1000 - a - b;
            printf("a = %d, b = %d, c = %d, a * b * c = %d\n", a, b, c, a * b * c);
            return 0;
        }
    }
    return 1;
}
