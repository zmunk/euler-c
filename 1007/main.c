#include <stdio.h>
#include <assert.h>

#define SIZE 15

int main(void) {

    int catalan[SIZE];

    catalan[0] = 1;
    printf("catalan[0]: %d\n", catalan[0]);

    for (int i = 1; i < SIZE; i++) {
        catalan[i] = 0;
        for (int j = 0; j < i; j++)
            catalan[i] += catalan[j] * catalan[i - 1 - j];
        printf("catalan[%d]: %d\n", i, catalan[i]);
    }

    int arabi[SIZE] = {0};

    arabi[0] = -1;
    printf("arabi[0]: %d\n", arabi[0]);

    for (int ar_index = 1; ar_index < SIZE; ar_index++) {
        int res = 0;
        for (int i = 0; i < ar_index; i++)
            res += arabi[i] * catalan[ar_index - 1 - i];
        printf("arabi[%d]: %d\n", ar_index, -res);
        arabi[ar_index] = -res;
        printf("arabi[%d] / arabi[%d]: %f\n", ar_index, ar_index - 1, (float)arabi[ar_index] / arabi[ar_index - 1]);
    }

    // res = catalan[0];
    // for (int i = 0; i < ar_index; i++)
    //     res += arabi[i] * catalan[ar_index - i];
    // printf("res: %d\n", res);
    // assert(res < 0);
    // arabi[ar_index++] = -res;

    // res = 0;
    // res += arabi[0] * catalan[4];
    // res += arabi[1] * catalan[3];
    // res += arabi[2] * catalan[2];
    // res += arabi[3] * catalan[1];
    // res += catalan[0];
    // printf("res: %d\n", res);
}
