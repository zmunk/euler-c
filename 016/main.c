#include "../lib/bignum.c"

int main(void) {
    Bignum num = {0};
    num.val = 1;

    for (int i = 0; i < 1000; i++) {
        add_into(&num, &num);
#ifdef DEBUG
        printf("%s\n", format_bignum(&num));
#endif
    }

    Bignum *node = &num;
    int acc = 0;
    while (node != NULL) {
        acc += node->val;
        node = node->next;
    }

    printf("%d\n", acc); // 1366

    return 0;

}



