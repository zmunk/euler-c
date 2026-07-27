#include <stdio.h>
#include <stdlib.h>

#define LIMIT 200

int main(void) {

    // number of ways to represent sum with one-pence
    // [sum] -> count
    int *counts = calloc(LIMIT + 1, sizeof(int));
    counts[0] = 1; // there is 1 way to make 0 so far (without any coins)

    int coins[] = {1, 2, 5, 10, 20, 50, 100, 200};

    for (int c = 0; c < (int)(sizeof(coins) / sizeof(coins[0])); c++) {
        int coin = coins[c];

        // number of ways to represent sum with both one-pence and two-pence
        // new_counts will be added to counts element-wise
        int *new_counts = calloc(LIMIT + 1, sizeof(int));

        // prev: sum so far without current coin
        for (int prev = 0; prev <= LIMIT; prev++) {
            int n = 0; // number of current coin
            while (1) {
                int sum = prev + n * coin;
                if (sum > LIMIT) break;
                new_counts[sum] += counts[prev];
                n++;
            }
        }

        free(counts);
        counts = new_counts;

#ifdef DEBUG
        printf("counts: [ ");
        for (int i = 0; i <= LIMIT; i++) {
            printf("%d ", counts[i]);
        }
        printf("]\n");
#endif

    }

    printf("%d\n", counts[200]);


}
