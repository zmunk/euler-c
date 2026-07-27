#include <stdbool.h>
#include "../lib/bignum.c"

int main(void) {
    Bignum num = bignum(1);
    for (int i = 1; i <= 100; i++) {
        scale(&num, i);
#ifdef DEBUG
        printf("%s\n", format_bignum(&num));
#endif
    }

    struct Node *node = &num;
    int acc = 0;
    while (node != NULL) {
        acc += node->val;
        node = node->next;
    }
    printf("acc: %d\n", acc);

}

