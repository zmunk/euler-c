#include <stdio.h>

int main(void) {
    int square_size = 1001;
    int k = (square_size / 2);
    int acc = 1;
    for (int i = 1; i <= k; i++) {
        acc += 16 * i * i + 4 * i + 4;
    }
    printf("acc: %d\n", acc);
}
