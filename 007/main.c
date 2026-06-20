#include <assert.h>
#include <stdio.h>

// We want the 10 001st prime, so the largest flag index must be: ⌊ 10001 * ln[ 10001 + ln( ln(10001) ) ] ⌋
//   python -c "from math import log; i=10001; print(int(i * ( log(i) + log(log(i)) )))"
#define PFLAGMAX 114319

int main(void) {
    // i is prime:     flags[i] == 0
    // i is not prime: flags[i] == 1
    int flags[PFLAGMAX + 1] = {0};
    flags[0] = 1; // setting non-prime
    flags[1] = 1;

    int pcount = 0;
    int pindex = 0;

    // We only need to iterate up to ⌊ √( PFLAGMAX ) ⌋ in order to process all of the flags
    for (int i = 2; i * i <= PFLAGMAX; i++) {
        if (flags[i] == 1) continue;

        pcount += 1;
        pindex = i;

        // i is the next prime
        // set all multiples of i, starting from i², to not prime
        for (int j = i * i; j <= PFLAGMAX; j += i) flags[j] = 1;
    }

    // printf("pcount: %d\n", pcount);
    assert(pcount < 10001);

    for (int i = pindex + 1; i <= PFLAGMAX; i++) {
        if (flags[i] == 1) continue;

        pcount += 1;
        // printf("pcount: %d\n", pcount);

        if (pcount == 10001) {
            printf("%d\n", i);
            return 0;
        }
    }

    return 1;
}
