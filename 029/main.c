#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

struct BaseNode {
    int base;
    struct BaseNode *next;
    struct BTNode *tree;
};

typedef struct BaseNode BaseNode;


BaseNode *create_base_node(int base) {
    BaseNode *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) exit(EXIT_FAILURE);
    *new_node = (BaseNode){.base = base};
    return new_node;
}

// binary tree node
typedef struct BTNode {
    int value;
    struct BTNode *left;
    struct BTNode *right;
} BTNode;

BTNode *create_binary_tree_node(int value) {
    BTNode *new_node = malloc(sizeof *new_node);
    if (new_node == NULL) exit(EXIT_FAILURE);
    *new_node = (BTNode){.value = value};
    return new_node;
}

// attach node to binary tree if it doesn't exist in the tree
// if exists already, return 1
// if didn't exist, return 0
int attach_node(BTNode *new_node, BTNode *node) {
    if (new_node->value < node->value) {
        if (node->left == NULL) {
            node->left = new_node;
        } else {
            return attach_node(new_node, node->left);
        }
    } else if (new_node->value > node->value) {
        if (node->right == NULL) {
            node->right = new_node;
        } else {
            return attach_node(new_node, node->right);
        }
    } else {
        return 1;
    }

    return 0;
}

// returns -1 if n is not a pure power of base
int try_get_exponent(int n, int base) {
    int exp = 0;
    while (n % base == 0) {
        n /= base;
        exp++;
    }
    if (n == 1) return exp;
    return -1;
}

int main(void) {
    BaseNode bases_root = { .base = 2 };

    int cnt = 0;
    int limit = 100;

    for (int a = 2; a <= limit; a++) {
        BaseNode *base_node = &bases_root;
        int exp = 1;
        while (1) {

            exp = try_get_exponent(a, base_node->base);
            if (exp > 0) {
#ifdef DEBUG
                printf("Base: %d\n", base_node->base);
#endif
                break;
            }

            if (base_node->next == NULL) {
#ifdef DEBUG
                printf("New base: %d\n", a);
#endif
                base_node->next = create_base_node(a);
                base_node = base_node->next;
                exp = 1;
                break;
            }

            base_node = base_node->next;
        }

#ifdef DEBUG
        printf("attaching: ");
#endif
        for (int b = 2; b <= limit; b++) {
            BTNode *new_node = create_binary_tree_node(b * exp);
            if (base_node->tree == NULL) {
                base_node->tree = new_node;
#ifdef DEBUG
                printf("%d ", b * exp);
#endif
                cnt++;
            } else {
                if (attach_node(new_node, base_node->tree) == 0) {
#ifdef DEBUG
                    printf("%d ", b * exp);
#endif
                    cnt++;
                }
            }
        }

#ifdef DEBUG
        printf("\n\n");
#endif
    }

    printf("%d\n", cnt);
}
