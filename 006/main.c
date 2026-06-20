#include <stdio.h>

int main(void) {
    int lim = 100;
    int acc = 0;
    for (int i = 1; i <= lim; i++) {
        for (int j = 1; j <= lim; j++) {
            if (i == j) continue;
            acc += i * j;
        }
    }
    printf("%d\n", acc);
    return 0;
}
