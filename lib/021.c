// Usage:
//
// #include "../lib/primes.c"
// #include "../lib/021.c"
//
// #define PLIM 200
//
// int main(void) {
//   int *primes = generate_primes_below(PLIM);
//   if (!primes) return 1;
//   printf("%d\n", sum_prop_div(220, primes, PLIM));
// }
//

// primelimit is the upper limit (exclusive) of the values of primes provided
int sum_prop_div(int n, int *primes, int primelimit) {
    int sum = -n;
    int d = 1;
    for (int i = 0; primes[i] != 0; i++) {
        int p = primes[i];
        int q = 1;
        int r = 1;
        while (n % p == 0) {
            n /= p;
            q *= p;
            r += q;
        }
        d *= r;
        if (n == 1) break;
    }

    if (n > 1) {
        if ((primelimit - 1) * (primelimit - 1) <= n) {
            printf("not enough primes\n");
            exit(EXIT_FAILURE);
        } else {
            d *= n + 1;
        }
    } else {
        assert(n == 1);
    }

    sum += d;

    if (sum < 0) exit(EXIT_FAILURE);

    return sum;
}

