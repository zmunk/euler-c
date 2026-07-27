#include <assert.h>
#include "../lib/primes.c"
#include "../lib/021.c"

#define PLIM 200

struct LinkedListNode {
    struct LinkedListNode *next;
    int val;
};

typedef struct LinkedListNode Node;

Node *attach_new_node(Node *node, int val) {
    Node *new_node = malloc(sizeof(*new_node));
    *new_node = (Node){.val = val};
    node->next = new_node;

    return new_node;
}

#define NUMFLAGS 28124

int main(void) {
    int *primes = generate_primes_below(PLIM);
    if (!primes) return 1;

    // j cannot be written as the sum of two abundant numbers if flags[i] == 0,
    // and can if flags[i] == 1
    char *flags = calloc(NUMFLAGS, sizeof(char));
    if (!flags) return 1;

    // abundant numbers linked list root
    Node root = {0};

    for (int i = 1; i < NUMFLAGS; i++) {
        if (sum_prop_div(i, primes, PLIM) <= i) continue;

        /*  i is abundant */
#ifdef DEBUG
        printf("i: %d\n", i);
#endif

        // set root node
        if (root.val == 0) {
            root.val = i;
            flags[i*2] = 1;
            continue;
        }

        // compute sums of pairs of abundant numbers up to i
        Node *node = &root;
        while (1) {
            int sum = node->val + i;

            if (sum < NUMFLAGS) flags[sum] = 1;

            if (node->next == NULL) break;

            node = node->next;
        }
        attach_new_node(node, i);
        if (i*2 < NUMFLAGS) flags[i*2] = 1;


    }

    int acc = 0;
    for (int i = 0; i < NUMFLAGS; i++) {
        if (flags[i] == 0) acc += i;
    }
    printf("acc: %d\n", acc);
}

