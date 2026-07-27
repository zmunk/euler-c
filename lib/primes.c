#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// limit is exclusive
// flags with indices that are not prime will be set to 1
// assumed that flags are preset to 0, signifying prime indices
// return value is -1 if failed
// return value is number of flags set to 1 if successful
//
// Usage:
//
//    char *flags = calloc(limit, sizeof(char));
//    if (!flags) return NULL;
//
//    int ones = populate_prime_flags(flags, limit);
//    if (ones == -1) return NULL;
//
//    ... // use flags
//
//    free(flags);
//
int populate_prime_flags(char *flags, int limit) {
    if (limit <= 2) return -1; // No primes below 2

    // i is prime if flags[i] == 0, and not prime if flags[i] == 1

    flags[0] = 1;
    flags[1] = 1;

    int onecount = 2;

    // We only need to iterate up to ⌊ √( limit ) ⌋ in order to process all of the flags
    for (int i = 2; i <= (limit - 1) / i; i++) {
        if (flags[i] == 1) continue;

        // set all multiples of i, starting from i², to not prime
        for (int j = i * i; j < limit; j += i) {
            if (flags[j] == 1) continue;

            flags[j] = 1;
            onecount++;
        }

    }

    return onecount;
}

// Usage:
//    int *primes = generate_primes_below(maxprime + 1);
//    if (!primes) return 1;
//    for (int i = 0; primes[i] != 0; i++) foo(primes[i]);
//    free(primes);
int *generate_primes_below(int limit) {
    if (limit <= 2) return NULL; // No primes below 2

    char *flags = calloc(limit, sizeof(char));
    if (!flags) return NULL;

    int ones = populate_prime_flags(flags, limit);
    if (ones == -1) return NULL;

    int pcount = limit - ones; // number of primes found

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

    int ones = populate_prime_flags(flags, pflagmax + 1);
    if (ones == -1) {
        free(primes);
        return NULL;
    }

    if (pflagmax + 1 - ones < numprimes) {
        printf("%d flags not sufficient to produce %d primes\n", pflagmax, numprimes);
        free(primes);
        return NULL;
    }

    int p = 0;
    for (int i = 0; i <= pflagmax; i++) {
        if (flags[i] == 0) {
            primes[p++] = i;
            if (p == numprimes) break;
        }
    }

    free(flags);

    return primes;
}
