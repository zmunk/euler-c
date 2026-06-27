#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Usage:
//    int *primes = generate_primes_below(maxprime + 1);
//    if (!primes) return 1;
//    for (int i = 0; primes[i] != 0; i++) foo(primes[i]);
//    free(primes);
int *generate_primes_below(int limit) {
    if (limit <= 2) return NULL; // No primes below 2

    // i is prime if flags[i] == 0, and not prime if flags[i] == 1
    char *flags = calloc(limit, sizeof(char));
    if (!flags) return NULL;

    flags[0] = 1;
    flags[1] = 1;

    int pcount = 0;
    int pindex = 2;

    // We only need to iterate up to ⌊ √( limit ) ⌋ in order to process all of the flags
    for (int i = 2; i <= (limit - 1) / i; i++) {
        if (flags[i] == 1) continue;

        pcount++;
        pindex = i;

        // set all multiples of i, starting from i², to not prime
        for (int j = i * i; j < limit; j += i) flags[j] = 1;
    }

    for (int i = pindex + 1; i < limit; i++) {
        if (flags[i] == 0) pcount++;
    }

    // allocate primes array
    int *primes = malloc((pcount + 1) * sizeof(int));
    if (!primes) {
        free(flags);
        return NULL;
    }

    // populate the primes array
    int index = 0;
    for (int i = 2; i < limit; i++) {
        if (flags[i] == 0) primes[index++] = i;
    }
    primes[index] = 0; // Sentinel value marking the end of the array

    free(flags);
    return primes;
}

// Usage:
//    int *primes = generate_n_primes(numprimes);
//    if (!primes) return 1;
//    ...
//    free(primes);
int *generate_n_primes(int numprimes) {
    int *primes = malloc(numprimes * sizeof(int));
    if (!primes) return NULL;

    // We want plen primes, so the largest flag index must be: ⌊ plen * [ ln plen + ln( ln plen ) ] ⌋
    // This upper limit works only for plen >= 6
    int pflagmax = 15; // minimum value
    if (numprimes >= 6)
        pflagmax = (int)(numprimes * (log(numprimes) + log(log(numprimes))));

    // i is prime if flags[i] == 0, and not prime if flags[i] == 1
    char *flags = calloc(pflagmax + 1, sizeof(char));
    if (!flags) {
        free(primes);
        return NULL;
    }

    flags[0] = 1;
    flags[1] = 1;

    int pcount = 0;
    int pindex = 2;

    // We only need to iterate up to ⌊ √( pflagmax ) ⌋ in order to process all of the flags
    for (int i = 2; i <= pflagmax / i; i++) {
        if (flags[i] == 1) continue;

        pindex = i;

        // i is the next prime
        primes[pcount++] = i;
        if (pcount == numprimes) break;

        // set all multiples of i, starting from i², to not prime
        for (int j = i * i; j <= pflagmax; j += i) flags[j] = 1;
    }

    for (int i = pindex + 1; i <= pflagmax; i++) {
        if (flags[i] == 0) {
            primes[pcount++] = i;
            if (pcount == numprimes) break;
        }
    }

    free(flags);

    if (pcount != numprimes) {
        printf("%d flags not sufficient to produce %d primes\n", pflagmax, numprimes);
        free(primes);
        return NULL;
    }

    return primes;
}
