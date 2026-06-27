#include <assert.h>
#include <stdio.h>
#include "../lib/primes.c"

int main(void) {
    int n = 10001;
    int *primes = generate_n_primes(n);
    if (!primes) return 1;
    printf("primes: %d\n", primes[n - 1]);
    free(primes);
    return 0;
}
