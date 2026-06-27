#include <stdio.h>
#include "../lib/primes.c"

// find the largest prime factor of the number 600851475143?
int main(void) {
    long target = 600851475143;
    int *primes = generate_primes_below(floor(sqrt(target)));
    if (!primes) return 1;

    int max = 0;

    for (int i = 0; primes[i] != 0; i++) {
        if (target % primes[i] == 0 && primes[i] > max) max = primes[i];
    }
    free(primes);

    printf("%d\n", max);

    return 0;
}
