#include <assert.h>
#include "../lib/primes.c"

#define PLIM 1000


int main(void) {
    char *flags = calloc(PLIM, sizeof(char));
    if (!flags) return 1;

    if (populate_prime_flags(flags, PLIM) == -1) {
        printf("Failed to generate prime flags");
        return 1;
    }

    int maxn = 0;
    int coefprod = 0;
    for (int i = 0; i < PLIM; i++) {
        if (flags[i] != 0) continue;
        int p1 = i;

        for (int a = -p1; a <= 1000; a++) {
#ifdef DEBUG
            printf("p1: %d\n", p1);
            printf("a: %d\n", a);
#endif

            int n = 0;

            while (1) {
                int q = n * n + a * n + p1;
                if (q >= PLIM) break;
                if (q < 0) break;
                if (flags[q] != 0) break;

#ifdef DEBUG
                printf("%d² + %d * %d + %d = %d (prime)\n", n, a, n, p1, q);
#endif

                n++;
            }
#ifdef DEBUG
            printf("n: %d\n", n);
            printf("\n");
#endif

            if (n > maxn) {
                maxn = n;
                coefprod = p1 * a;

#ifdef DEBUG
                printf("maxn: %d\n", maxn);
                printf("p1: %d\n", p1);
                printf("a: %d\n", a);
                printf("\n");
#endif
            }
        }
    }

    free(flags);

    printf("coefprod: %d\n", coefprod);

    // printf("cnt: %d\n", cnt);



}
