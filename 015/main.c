#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <string.h>
#include "../lib/bignum.c"


void print_node(struct Node node) {
    if (node.next == NULL) {
        printf("node(%d)\n", node.val);
    } else {
        printf("node(%d, next: node(%d))\n", node.val, node.next->val);
    }
}

#define NUM_DISPLAY_WIDTH 3 // minimum width to display a number

#define ARRLEN 21

void print_numbers(struct Node *arr, int arrlen) {
    for (int i = 0; i < arrlen; i++)
        print_bignum(&arr[i], NUM_DISPLAY_WIDTH);
    printf("\n");
}

char *count_routes(int grid_size, int debug) {
    struct Node arr[ARRLEN];

    // reset all nodes
    for (int i = 0; i < ARRLEN; i++) arr[i] = (struct Node){0};

    arr[0].val = 1;

    for (int w = 1; w < 2 * grid_size + 1; w++) {
        for (int i = w; i > 0; i--) {
            if (i >= ARRLEN) continue;
            add_into(&arr[i], &arr[i - 1]);
        }
        if (debug) print_numbers(arr, ARRLEN);
    }
    return format_bignum(&arr[grid_size]);
}

int main(void) {
#ifdef DEBUG
    assert(strcmp(count_routes(2, 1), "6") == 0);
#endif

    assert(strcmp(count_routes(2, 0), "6") == 0);

    printf("%s\n", count_routes(20, 0)); // 137846528820
}
