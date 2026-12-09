#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

struct Node {
    uint8_t val;
    struct Node *next;
};

typedef struct Node Bignum;

// does nothing if node->next exists
// otherwise creates node->next and zero-initializes it
void ensure_next(struct Node *node) {
    if (node->next != NULL) return;
    struct Node *next = malloc(sizeof *next);
    if (next == NULL) exit(EXIT_FAILURE);
    *next = (struct Node){0};
    node->next = next;
}

// num will be modified (num := num + other + carry)
static void add_into_impl(struct Node *num, struct Node *other, int carry) {
    int sum = num->val + other->val + carry;
    num->val = sum % 10;
    carry = sum / 10;
    if (other->next == NULL) {
        while (carry > 0) {
            ensure_next(num);
            num = num->next;
            sum = num->val + carry;
            num->val = sum % 10;
            carry = sum / 10;
        }
    } else {
        ensure_next(num);
        add_into_impl(num->next, other->next, carry);
    }
}

// num will be modified (num := num + other)
void add_into(struct Node *num, struct Node *other) {
    add_into_impl(num, other, 0);
}

char *format_bignum(struct Node *node) {
    int len = 0;
    struct Node *curr = node;
    while (curr != NULL) {
        len += 1;
        curr = curr->next;
    }

    char *s = malloc(len + 1);
    if (!s) {
        printf("Failed to print number\n");
        exit(EXIT_FAILURE);
    }
    s[len] = '\0';

    int i = len - 1;
    curr = node;
    while (curr != NULL) {
        assert(i >= 0 && i < len);
        assert(curr->val >= 0 && curr->val <= 9);
        s[i] = '0' + curr->val;
        curr = curr->next;
        i -= 1;
    }

    return s;
}

// create bignum from n
struct Node bignum(int n) {
    struct Node root = {0};
    root.val = n % 10;

    struct Node *node = &root;
    int rem = n / 10;
    while (rem > 0) {
        ensure_next(node);
        node = node->next;
        node->val = rem % 10;
        rem /= 10;
    }

    return root;
}

// w: cell width
void print_bignum(struct Node *node, int w) {
    char *s = format_bignum(node);
    int lpad = w - strlen(s);
    if (lpad > 0) printf("%*s", lpad, "");
    printf("%s", s);
}


typedef struct Node Bignum;

// scale src by n
// if accumulate == true, add to dst
// if accumulate == false, write to dst
void scale_impl(struct Node *src, int n, struct Node *dst, bool accumulate) {
    int prod = src->val * n;
    if (accumulate) prod += dst->val;
    dst->val = prod % 10;
    int carry = prod / 10;
    while (carry > 0 || src->next != NULL) {

        ensure_next(dst);
        dst = dst->next;

        prod = carry;
        if (accumulate) prod += dst->val;
        // prod = dst->val + carry;

        if (src->next != NULL) {
            src = src->next;
            prod += src->val * n;
        }

        dst->val = prod % 10;
        carry = prod / 10;
    }
}

// create new bignum from product of two bignums
void product_impl(struct Node *factor1, struct Node *factor2, struct Node *res) {
    scale_impl(factor1, factor2->val, res, true);
    if (factor2->next != NULL) {
        ensure_next(res);
        product_impl(factor1, factor2->next, res->next);
    }
}

Bignum product(Bignum *factor1, Bignum *factor2) {
    Bignum res = {0};
    product_impl(factor1, factor2, &res);
    return res;
}

// scale num by n in place
void scale(Bignum *num, int n) {
    scale_impl(num, n, num, false);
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
