#include "number.c"
#include "../lib/primes.c"

#define PLIM 10000
#define CLIM 10000000

struct LinkedListNode {
    struct LinkedListNode *next;
    int prime;
    int exp;
};

struct LinkedListNode *new_linked_list_node(int p) {
    struct LinkedListNode *new_node = malloc(sizeof(struct LinkedListNode));
    *new_node = (struct LinkedListNode){.prime = p};
    return new_node;
}

void free_linked_list_node(struct LinkedListNode *node) {
    if (node == NULL) return;
    free_linked_list_node(node->next);
    free(node);
}

void print_linked_list_node(struct LinkedListNode *node) {
    printf("(%d, %d)\n", node->prime, node->exp);
}

void print_linked_list(struct LinkedListNode *node) {
    while (node != NULL) {
        printf("(%d, %d) ", node->prime, node->exp);
        node = node->next;
    }
    printf("\n");
}

typedef struct LinkedListNode Node;

Node *get_last_factors_node(int j, int p, Node *factor_list_roots[], Node *factor_lists[]) {
    Node *new_node = new_linked_list_node(p);
    if (factor_list_roots[j] == NULL) {
        factor_list_roots[j] = new_node;
    } else {
        factor_lists[j]->next = new_node;
    }
    factor_lists[j] = new_node;
    return new_node;
}

Node **get_factor_lists(int lim, int *primes) {
    Node **factor_list_roots = calloc(lim, sizeof(Node *));
    if (!factor_list_roots) exit(EXIT_FAILURE);
    Node **factor_lists = calloc(lim, sizeof(Node *)); // points at the last node in linked list
    if (!factor_lists) exit(EXIT_FAILURE);

    int *remainders = malloc(lim * sizeof(int));
    if (!remainders) exit(EXIT_FAILURE);
    for (int i = 0; i < lim; i++) remainders[i] = i;

    int last_p = 0;

    for (int i = 0; primes[i] != 0; i++) {
        int p = primes[i];

        last_p = p;
        if (p * p > lim) break;

        for (int j = p; j < lim; j += p) {
            Node *factors = get_last_factors_node(j, p, factor_list_roots, factor_lists);
            while (remainders[j] % p == 0) {
                factors->exp += 1;
                remainders[j] /= p;
            }
        }
    }

    assert(last_p != 0);

    for (int i = last_p; i < lim; i++) {
        if (remainders[i] > 1) {
            Node *factors = get_last_factors_node(i, remainders[i], factor_list_roots, factor_lists);
            factors->exp += 1;
        }
    }

    free(factor_lists);

    return factor_list_roots;
}

Node *mul_prime_factors(Node *num, Node *other) {
    Node *res = new_linked_list_node(-1);
    Node *res_root = res;

    while (num != NULL || other != NULL) {
        int prime;
        if (num != NULL && (other == NULL || num->prime < other->prime))
            prime = num->prime;
        else
            prime = other->prime;

        int exp = 0;
        if (num != NULL && num->prime == prime) {
            exp += num->exp;
            num = num->next;
        }
        if (other != NULL && other->prime == prime) {
            exp += other->exp;
            other = other->next;
        }

        if (res->prime == -1) {
            res->prime = prime;
            res->exp = exp;
        } else {
            res->next = new_linked_list_node(prime);
            res->next->exp = exp;
            res = res->next;
        }
    }
    return res_root;
}

// given two linked lists containing the prime factors of two numbers
// multiple the numbers by adding the exponents of each of the factors from num
// into dest
// performed in place
void mul_prime_factors_mut(Node *dest, Node *num) {
    if (num == NULL) return;
    if (dest->prime == -1) dest->prime = num->prime;

    assert(num != NULL);
    assert(dest != NULL);

    while (num != NULL && dest->prime > num->prime) {
        // while (num != NULL && dest != NULL && dest->prime > num->prime) {
        assert(num != NULL);
        // assert(
        Node *next = dest->next;
        dest->next = new_linked_list_node(dest->prime);
        dest->next->exp = dest->exp;
        dest->next->next = next;

        dest->prime = num->prime;
        dest->exp = num->exp;

        dest = dest->next;

        num = num->next;

        // if (num == NULL) return;

        // assert(num != NULL);
        // assert(dest != NULL);
    }

    while (num != NULL) {
        assert(dest->prime <= num->prime);
        while(dest->prime < num->prime) {
            if (dest->next == NULL) {
                Node *new_node = new_linked_list_node(num->prime);
                dest->next = new_node;
                dest = new_node;
                break;
            }

            if (dest->next->prime > num->prime) {
                Node *new_node = new_linked_list_node(num->prime);
                new_node->next = dest->next;
                dest->next = new_node;
                dest = new_node;
                break;
            }

            dest = dest->next;
        }
        assert(dest->prime == num->prime);
        dest->exp += num->exp;
        num = num->next;
    }
}

Node *factorial(int n, Node **factor_list_roots) {
    assert(n >= 2);
    Node *res_root = new_linked_list_node(-1);
    for (int i = 2; i < n + 1; i++) {
        Node *node = factor_list_roots[i];
        assert(node != NULL);
        mul_prime_factors_mut(res_root, node);
    }
    return res_root;
}

// (2n)! / ( n! * (n + 1)! )
Node *generate_catalan(int n, Node **prime_factors) {
    assert(n >= 2);
    Node *num = new_linked_list_node(-1); // numerator
    Node *denom = new_linked_list_node(-1); // denominator
    mul_prime_factors_mut(denom, prime_factors[n + 1]);
    for (int i = 1; i < n + 1; i++) {
        mul_prime_factors_mut(num, prime_factors[n + i]);
        mul_prime_factors_mut(denom, prime_factors[i]);
    }
    // printf("num: ");
    // print_linked_list(num);
    // printf("denom: ");
    // print_linked_list(denom);

    Node *num_root = num;
    Node *denom_root = denom;
    Node *prev_num = NULL;
    while (denom != NULL) {
        assert(num->prime <= denom->prime);
        while(num->prime < denom->prime) {
            prev_num = num;
            num = num->next;
        }
        assert(denom->prime == num->prime);

        assert(denom->exp <= num->exp);
        num->exp -= denom->exp;
        if (num->exp == 0) {
            Node *next = num->next;
            free(num);
            if (prev_num == NULL) {
                num_root = next;
            } else {
                prev_num->next = next;
            }
            num = next;
        }

        denom = denom->next;
    }

    // printf("num: ");
    // print_linked_list(num_root);
    // printf("denom: ");
    // print_linked_list(denom_root);

    free_linked_list_node(denom_root);
    return num_root;
}

int catalan(void) {

    int *primes = generate_primes_below(PLIM);
    printf("Primes generated.\n");

    Node **factor_list_roots = get_factor_lists(CLIM, primes);
    printf("Prime factors generated.\n");

    // for (int i = 2; i < CLIM; i++) {
    //     printf("%d  ", i);
    //     print_linked_list(factor_list_roots[i]);
    // }

    // ---

    // Node *two_fact = new_linked_list_node(2);
    // two_fact->exp = 1;

    // Node **factorials = calloc(CLIM, sizeof(Node *));
    // if (!factorials) exit(EXIT_FAILURE);
    // factorials[2] = factor_list_roots[2];
    Node *f = new_linked_list_node(2);
    f->exp = 1;
    for (int i = 3; i < CLIM; i++) {
        mul_prime_factors_mut(f, factor_list_roots[i]);
        // factorials[i] = mul_prime_factors(factorials[i - 1], factor_list_roots[i]);
        if (i % 100 == 0) {
            printf("i: %d\n", i);
        }
    }
    // printf("%d  ", i);
    // print_linked_list(three_fact);

    // Node *



    // int i = 3;
    // Node *c = generate_catalan(i, factor_list_roots);
    // print_linked_list(c);
    // for (int i = 2; i < CLIM; i++) {
    //     printf("i: %d\n", i);
    //     factorial(i, factor_list_roots);
    //     // Node *c = generate_catalan(i, factor_list_roots);
    //     // print_linked_list(c);
    // }

    // print_linked_list_node(c);
    // print_linked_list_node(c->next);
    // print_linked_list_node(c->next->next);

    // printf("starting\n");
    // Node *f = factorial(10, factor_list_roots);
    // print_linked_list(f);
    // // Node *f = factorial(10000, factor_list_roots);
    // printf("done\n");

    // ---

    free(primes);

    for (int i = 0; i < CLIM; i++) free_linked_list_node(factor_list_roots[i]);
    free(factor_list_roots);
}
