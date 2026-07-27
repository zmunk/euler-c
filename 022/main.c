#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// binary tree node
typedef struct BTNode {
    int value;
    struct BTNode *left;
    struct BTNode *right;
} BTNode;

// return -1, 0, or 1
// if a is substring of b, a < b
int compare_strings(int left_ind, int right_ind, FILE *f) {

    int offset = 0;
    char l, r;

    while (1) {
        fseek(f, left_ind + offset, SEEK_SET);
        l = fgetc(f);

        fseek(f, right_ind + offset, SEEK_SET);
        r = fgetc(f);

        if (l == '"' && r == '"') return 0;
        if (l == '"') return -1;
        if (r == '"') return 1;
        if (l < r) return -1;
        if (l > r) return 1;

        offset++;
    }
}

void print_name(int start_ind, FILE *f) {
    fseek(f, start_ind, SEEK_SET);
    char c;
    while ((c = fgetc(f)) != '"') printf("%c", c);
}

void attach_node(BTNode *new_node, BTNode *node, FILE *f) {
    int cmd = compare_strings(new_node->value, node->value, f);
    if (cmd < 0) {

#ifdef DEBUG
        print_name(new_node->value, f);
        printf(" < ");
        print_name(node->value, f);
        printf("\n");
#endif

        if (node->left == NULL) {
            node->left = new_node;
        } else {
            attach_node(new_node, node->left, f);
        }
    } else {

#ifdef DEBUG
        print_name(new_node->value, f);
        printf(" > ");
        print_name(node->value, f);
        printf("\n");
#endif

        if (node->right == NULL) {
            node->right = new_node;
        } else {
            attach_node(new_node, node->right, f);
        }
    }
}

int get_score(int start_ind, FILE *f) {
    fseek(f, start_ind, SEEK_SET);
    char c;
    int score = 0;
    while ((c = fgetc(f)) != '"') score += c - 'A' + 1;
    return score;
}

// returns updated index
void compute_score(BTNode *node, FILE *f, int *index, int *score) {
    if (node->left != NULL)
        compute_score(node->left, f, index, score);

    int name_score = get_score(node->value, f);

#ifdef DEBUG
    printf("%d ", *index);
    print_name(node->value, f);
    printf(" (%d)", name_score);
    printf("\n");
#endif

    *score += *index * name_score;

    (*index)++;

    if (node->right != NULL)
        compute_score(node->right, f, index, score);
}

int main(void) {
    FILE *f = fopen("inputs/022.txt", "r");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    // [i] -> index of first character of i-th name in file
    // -1 marks the end of the array
    int *name_indices = malloc(10000 * sizeof(int));

    BTNode tree = {0};

    char ch;
    int ch_ind = 0;

    ch = fgetc(f);
    ch_ind++;
    assert(ch == '"');

    int i = 0;
    // while (i < 1000) {
    while (1) {

        name_indices[i] = ch_ind;
        i++;

        // --- add node to tree

        if (tree.value == 0) {
            tree.value = ch_ind;

#ifdef DEBUG
            printf("root: ");
            print_name(ch_ind, f);
            printf("\n");
#endif

        } else {

            // create new node
            BTNode *new_node = malloc(sizeof *new_node);
            if (new_node == NULL) exit(EXIT_FAILURE);
            *new_node = (BTNode){0};

            new_node->value = ch_ind;

#ifdef DEBUG
            printf("attaching ");
            print_name(ch_ind, f);
            printf("\n");
#endif

            attach_node(new_node, &tree, f);
        }

        // ---

        fseek(f, ch_ind, SEEK_SET);

        while (fgetc(f) != '"') ch_ind++;
        ch_ind++;

        ch = fgetc(f);
        ch_ind++;

        if (ch == EOF) break;
        assert(ch == ',');

        ch = fgetc(f);
        ch_ind++;

        assert(ch == '"');
    }

    name_indices[i] = -1; // end marker

    int index = 1;
    int score = 0;
    compute_score(&tree, f, &index, &score);

    printf("score: %d\n", score);

    free(name_indices);
}
