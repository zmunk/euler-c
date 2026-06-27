#include "../lib/primes.c"

int main(void) {
    int numprimes = 2000;
    int *primes = generate_n_primes(numprimes);
    if (!primes) return 1;

    int tri = 1;
    int i = 2;
    while (1) {
        int d = tri;
        int num_divisors = 1;
        for (int j = 0; j < numprimes; j++) {
            int p = primes[j];

            int count = 0; // number of times p divides tri
            while (d % p == 0) {
                d /= p;
                count++;
            }

            num_divisors *= (count + 1);

            if (d == 1) break;
        }
        if (d > 1) {
            printf("Not enough primes\n");
            free(primes);
            return 1;
        }

#ifdef DEBUG
        printf("tri: %d, num divisors: %d\n", tri, num_divisors);
#endif

        if (num_divisors > 500) {
            printf("%d\n", tri);
            free(primes);
            return 0;
        }

        tri += (i++);
    }

    free(primes);
    return 1;
}

