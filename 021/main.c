#include <assert.h>
#include "../lib/primes.c"
#include "../lib/021.c"

#define PLIM 200

int main(void) {
   int *primes = generate_primes_below(PLIM);
   if (!primes) return 1;

   assert(sum_prop_div(220, primes, PLIM) == 284);

   int acc = 0;
   for (int i = 2; i <= 10000; i++) {
       int d = sum_prop_div(i, primes, PLIM);
       if (d == i) continue;
       if (sum_prop_div(d, primes, PLIM) == i)
           acc += i;
   }
   printf("acc: %d\n", acc);

   free(primes);
}
