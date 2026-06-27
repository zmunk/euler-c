#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include "../lib/primes.c"

int main(void) {
    int *primes = generate_primes_below(2000000);
    if (!primes) return 1;

    unsigned long int acc = 0;

    for (int i = 0; primes[i] != 0; i++) acc += primes[i];

    free(primes);

    printf("%lu\n", acc);

    assert(acc == 142913828922);

    return 0;
}
