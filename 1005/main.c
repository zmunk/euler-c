#include <assert.h>
#include "../lib/primes.c"
#include "../lib/bignum.c"

struct LinkedListNode {
    struct LinkedListNode *next;
    int p; // prime
    Bignum k;
};

typedef struct LinkedListNode Node;

Node *create_node(int p, Bignum k) {
    Node *node = malloc(sizeof(*node));
    *node = (Node){.p = p, .k = k};
    return node;
}


void inspect_paths_impl(Node *paths[], int depth, int sum, int min, int max_depth) {
    if (max_depth != -1 && depth > max_depth) return;

    if (sum == 0) return;

    int indent = depth * 2;

    Node *node = paths[sum];

    while (node != NULL) {
        if (node->p > min) {
            printf("%*s%d", indent, "", node->p);

            // print '({k})' if k is bigger than 1
            if (node->k.val != 1 || node->k.next != NULL)
                printf(" (%s)", format_bignum(&node->k));

            printf("\n");

            inspect_paths_impl(paths, depth + 1, sum - node->p, node->p, max_depth);
        }
        node = node->next;
    }
}

void inspect_paths(Node *paths[], int sum, int max_depth) {
    inspect_paths_impl(paths, 0, sum, 0, max_depth);
}

Bignum agg_num_paths(Node *paths[], int sum) {
    Node *node = paths[sum];

    Bignum num_paths = bignum(0);

    while (node != NULL) {
        add_into(&num_paths, &node->k);
        node = node->next;
    }
    return num_paths;
}

// Note: fails if other > num
void subtract_in_place_impl(Bignum *num, Bignum *other, int carry) {
    int sum = num->val - other->val + carry;
    if (sum < 0) {
        num->val = sum + 10;
        carry = -1;
    } else {
        num->val = sum;
        carry = 0;
    }

    assert(num->val >= 0 && num->val < 10);

    if (other->next == NULL) {
        while (carry < 0) {
            ensure_next(num);
            num = num->next;
            sum = num->val + carry;
            if (sum < 0) {
                num->val = sum + 10;
                carry = -1;
            } else {
                num->val = sum;
                carry = 0;
            }
            assert(num->val >= 0 && num->val < 10);
        }
        return;
    }

    if (num->next == NULL) {
        printf("Bignum subtraction error: other > num\n");
        exit(EXIT_FAILURE);
    }

    subtract_in_place_impl(num->next, other->next, carry);
}

void trim_zeros(Bignum *num) {
    Bignum *original_num = num;
    Bignum *last_nonzero = NULL;
    while (num != NULL) {
        if (num->val > 0) last_nonzero = num;
        num = num->next;
    }
    if (last_nonzero == NULL) {
        original_num->val = 0;
        original_num->next = NULL;
    } else {
        last_nonzero->next = NULL;
    }
}

void subtract_in_place(Bignum *num, Bignum *other) {
    subtract_in_place_impl(num, other, 0);
    trim_zeros(num);
}


// int division
// returns rem
int divide_in_place_impl(Bignum *num, int divisor) {
    if (num->next != NULL) {
        int next_rem = divide_in_place_impl(num->next, divisor);
        num->val += next_rem * 10;
    }
    int rem = num->val % divisor;
    num->val /= divisor;
    return rem;
}

void divide_in_place(Bignum *num, int divisor) {
    divide_in_place_impl(num, divisor);
    trim_zeros(num);
}

void inspect_bignum(Bignum *num) {
    printf("[ ");
    while (num != NULL) {
        printf("%d ", num->val);
        num = num->next;
    }
    printf("]\n");
}


// (num > other) ->  1
// (num < other) -> -1
// otherwise     ->  0
int compare_bignums(Bignum *num, Bignum *other) {
    if (num->next == NULL) {
        if (other->next != NULL) return -1;

        // both are NULL

        if (num->val > other->val) return 1;
        if (num->val < other->val) return -1;
        return 0;

    }

    if (other->next == NULL) return 1;

    int cmp = compare_bignums(num->next, other->next);
    if (cmp == 0) {
        if (num->val > other->val) return 1;
        if (num->val < other->val) return -1;
        return 0;
    }

    if (cmp > 0) return 1;
    assert(cmp < 0);
    return -1;
}

// #define TOTAL 20
#define TOTAL 2026

// 826079755
int main(void) {
    Node *paths[TOTAL + 1] = {0};

    paths[0] = create_node(0, bignum(1));

    int *primes = generate_primes_below(TOTAL + 1);
    if (!primes) return 1;

    // get number of primes
    int plen = 0;
    while (primes[plen] != 0) plen++;

    // process primes from largest to smallest
    for (int i = plen - 1; i >= 0; i--) {
        int prime = primes[i];

        for (int j = TOTAL; j >= 0; j--) {
            if (paths[j] == NULL) continue;

            int sum = j + prime;

            if (sum > TOTAL) continue;

            Bignum k = bignum(0);
            Node *node = paths[j];
            while (node != NULL) {
                add_into(&k, &node->k);
                node = node->next;
            }

            Node *new_node = create_node(prime, k);
            if (paths[sum] != NULL) new_node->next = paths[sum];
            paths[sum] = new_node;
        }
    }
    free(primes);

    Bignum one = bignum(1);

    Bignum path_index = agg_num_paths(paths, TOTAL);
    subtract_in_place(&path_index, &one);
    divide_in_place(&path_index, 2);

    int sum = TOTAL;

    Node *node;
    node = paths[sum];

    int prime = -1;

    Bignum path_prod = bignum(1);

    while (sum > 0) {
        while (1) {

            if (prime > 0 && node->p <= prime) {
                assert(node->next != NULL);
                node = node->next;
                continue;
            }

            if (compare_bignums(&path_index, &node->k) >= 0) {
                subtract_in_place(&path_index, &node->k);
                node = node->next;
                continue;
            }

            prime = node->p;

#ifdef DEBUG
            printf("taking prime %d, remaining: %d\n", prime, sum);
#endif

            sum = sum - prime;
            scale(&path_prod, prime); // prod *= prime

            node = paths[sum];
            break;
        }
    }

    char *path_prod_str = format_bignum(&path_prod);
    printf("path_prod[-9:]: %s\n", path_prod_str + strlen(path_prod_str) - 9);
}

