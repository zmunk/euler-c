#include <stdio.h>
#include <assert.h>
#include "../lib/primes.c"

#define PLEN 8

int main(void) {
    int *primes = generate_n_primes(PLEN);
    if (!primes) return 1;

    int factors[PLEN] = {0};

    for (int n = 2; n <= 20; n++) {
        for (int i = 0; i < PLEN; i++) {
            int d = n;
            int p = primes[i];
            int factor = 1;
            while (d % p == 0) {
                d /= p;
                factor *= p;
            }

            if (factor > factors[i]) factors[i] = factor;
        }
    }

    free(primes);

    int res = 1;
    for (int i = 0; i < PLEN; i++) {
        res *= factors[i];
    }
    printf("%d\n", res);

#ifdef DEBUG
    printf("[");
    for (int i = 0; i < PLEN; i++) {
        printf(" %d ", factors[i]);
        if (i < PLEN - 1)
            printf(",");
        else
            printf("]\n");
    }
#endif

    return 0;
}
