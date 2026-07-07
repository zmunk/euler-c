#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include <string.h>


struct Node {
    uint8_t val;
    struct Node *next;
};

void print_node(struct Node node) {
    if (node.next == NULL) {
        printf("node(%d)\n", node.val);
    } else {
        printf("node(%d, next: node(%d))\n", node.val, node.next->val);
    }
}

char *format_number(struct Node *node) {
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

#define NUM_DISPLAY_WIDTH 3 // minimum width to display a number

void print_number(struct Node *node) {
    char *s = format_number(node);
    int lpad = NUM_DISPLAY_WIDTH - strlen(s);
    if (lpad > 0) printf("%*s", lpad, "");
    printf("%s", s);
}

struct Node create_number(int n) {
    struct Node root = {0};

    struct Node *curr = &root;

    while (1) {
        curr->val = n % 10;
        n /= 10;
        if (n == 0) break;
        struct Node *next = malloc(sizeof *next);
        if (next == NULL) exit(EXIT_FAILURE);
        *next = (struct Node){0};
        curr->next = next;
        curr = next;
    }
    return root;
}

// does nothing if node->next exists
// otherwise creates node->next and initializes to {0}
void ensure_next(struct Node *node) {
    if (node->next != NULL) return;
    struct Node *next = malloc(sizeof *next);
    if (next == NULL) exit(EXIT_FAILURE);
    *next = (struct Node){0};
    node->next = next;
}

// num will be modified (num := num + other) 
void add_to_number(struct Node *num, struct Node *other, int carry) {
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
        add_to_number(num->next, other->next, carry);
    }
}

#define ARRLEN 21

void print_numbers(struct Node *arr, int arrlen) {
    for (int i = 0; i < arrlen; i++)
        print_number(&arr[i]);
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
            add_to_number(&arr[i], &arr[i - 1], 0);
        }
        if (debug) print_numbers(arr, ARRLEN);
    }
    return format_number(&arr[grid_size]);
}

int main(void) {
#ifdef DEBUG
    assert(strcmp(count_routes(2, 1), "6") == 0);
#endif

    assert(strcmp(count_routes(2, 0), "6") == 0);

    printf("%s\n", count_routes(20, 0)); // 137846528820
}
