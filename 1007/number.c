#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>

typedef struct Digit {
    uint8_t val;
    struct Digit *next;
} Digit;

typedef struct Number {
    Digit *first_digit;
    bool neg; // 0 -> positive, 1 -> negative
} Number;


///// initializers /////

Digit *new_digit(int n) {
    assert(n >= 0 && n < 10);
    Digit *node = malloc(sizeof(*node));
    *node = (Digit){.val = n};
    return node;
}

Digit *get_next_digit(Digit *node);

Number new_number(int n) {
    bool neg = 0;
    if (n < 0) {
        neg = 1;
        n = -n;
    }
    Digit *first_digit = new_digit(n % 10);

    Digit *node = first_digit;

    int rem = n / 10;
    while (rem > 0) {
        Digit *next = get_next_digit(node);
        next->val = rem % 10;

        node = node->next;
        rem /= 10;
    }

    return (Number){ .first_digit = first_digit, .neg = neg };
}

///// utility functions /////

// if no next node, create node, then return it
Digit *get_next_digit(Digit *node) {
    if (node->next != NULL) return node->next;
    Digit *next = new_digit(0);
    node->next = next;
    return next;
}

// free the digits of number
void free_number(Number num) {
    Digit *curr = num.first_digit;
    while (curr != NULL) {
        Digit *next = curr->next;
        free(curr);
        curr = next;
    }
}

///// operations /////

void add_digits_mut(Digit *target, Digit *num, bool carry) {
    assert(target != NULL);
    int sum = target->val;
    if (carry) sum += 1;
    if (num != NULL) sum += num->val;
    assert(sum >= 0 && sum < 20);
    target->val = sum % 10;
    carry = sum >= 10;
    if (num != NULL) num = num->next;
    if (num == NULL && !carry) return;
    add_digits_mut(get_next_digit(target), num, carry);
}

void subtract_mut(Number *target, Number *num);
bool subtract_digits_mut(Digit *target, Digit *num);

void add_mut(Number *target, Number *num) {
    if ((target->neg && !num->neg) || (!target->neg && num->neg)) {
        // one of target and num is negative, the other is 0 or positive
        bool flipped = subtract_digits_mut(target->first_digit, num->first_digit);
        if (flipped) target->neg = !target->neg;
    } else {
        add_digits_mut(target->first_digit, num->first_digit, false);
    }
}

void print_number(Number n);
char *format_number(Number n);
void debug_number(Number n);

void test_addition(void) {
    {
        Number a = new_number(72);
        Number b = new_number(58);
        add_mut(&a, &b);
        assert(strcmp(format_number(a), "130") == 0);
    }

    {
        Number a = new_number(-72);
        Number b = new_number(-58);
        add_mut(&a, &b);
        assert(strcmp(format_number(a), "-130") == 0);
    }

    {
        Number a = new_number(0);
        Number b = new_number(-15);
        add_mut(&a, &b);
        assert(strcmp(format_number(a), "-15") == 0);
    }

    {
        Number a = new_number(-72);
        Number b = new_number(58);
        add_mut(&a, &b);
        assert(strcmp(format_number(a), "-14") == 0);
    }

}

// subtract num from target in place
// returns true if overflow
// assumes both numbers are positive
bool subtract_digits_mut_impl(Digit *target, Digit *num, bool carry) {
    assert(target != NULL);
    if (num == NULL && !carry) return false;

    // if (num != NULL)
    //     printf("num: %d\n", num->val);
    // else
    //     printf("num: NULL\n");
    // printf("target: %d\n", target->val);
    // printf("carry: %d\n", carry);

    int sum = target->val;
    if (num != NULL) sum -= num->val;
    if (carry) sum -= 1;
    // printf("sum: %d\n", sum);

    assert(sum >= -10 && sum < 10);
    carry = sum < 0;
    if (carry) sum += 10;
    target->val = sum;

    // printf("sum: %d\n", sum);
    // printf("\n");

    if (num != NULL) num = num->next;
    if (num != NULL) return subtract_digits_mut_impl(get_next_digit(target), num, carry);
    return carry;
}

void complement_mut(Digit *num, bool carry);
void trim_leading_zeros(Digit *num);

// returns true if result is negative
bool subtract_digits_mut(Digit *target, Digit *num) {
    bool overflow = subtract_digits_mut_impl(target, num, false);
    // printf("overflow: %d\n", overflow);
    // debug_number(target);
    if (!overflow) return false;
    complement_mut(target, false);
    trim_leading_zeros(target);
    return true;
}


// e.g. 2 -> 8, 36 -> 64
void complement_mut(Digit *num, bool carry) {
    if (num == NULL) return;
    if (carry) {
        num->val = 9 - num->val;
    } else if (num->val > 0) {
        num->val = 10 - num->val;
        carry = true;
    }
    complement_mut(num->next, carry);
}

void trim_leading_zeros(Digit *num) {
    Digit *node = num;
    Digit *last = NULL;
    while (node != NULL) {
        if (node->val > 0) last = node;
        node = node->next;
    }
    if (last == NULL) {
        num->val = 0;
        num->next = NULL;
    } else {
        last->next = NULL;
    }
}

void subtract_mut(Number *target, Number *num) {
    // if (target->neg && num->neg) {
    //     printf("both negative\n");
    // } else if (!target->neg && !num->neg) {
    //     printf("both positive\n");
    // }
    if ((target->neg && num->neg) || (!target->neg && !num->neg)) {
        bool flipped = subtract_digits_mut(target->first_digit, num->first_digit);
        if (flipped) target->neg = !target->neg;
    } else {
        add_digits_mut(target->first_digit, num->first_digit, false);
    }
}


void test_subtraction(void) {
    {
        Number a = new_number(72);
        Number b = new_number(58);
        subtract_mut(&a, &b);
        assert(strcmp(format_number(a), "14") == 0);
    }

    {
        Number a = new_number(58);
        Number b = new_number(72);
        subtract_mut(&a, &b);
        assert(strcmp(format_number(a), "-14") == 0);
    }

    {
        Number a = new_number(-58);
        Number b = new_number(72);
        subtract_mut(&a, &b);
        assert(strcmp(format_number(a), "-130") == 0);
    }

    {
        Number a = new_number(0);
        Number b = new_number(-73);
        subtract_mut(&a, &b);
        assert(strcmp(format_number(a), "73") == 0);
    }

    {
        Number a = new_number(42);
        Number b = new_number(132);
        subtract_mut(&a, &b);
        assert(strcmp(format_number(a), "-90") == 0);
    }
}

// multiple num by scalar and add to dest
// assumed that both dest and num have the same sign
void scale_digits_into(Digit *dest, Digit *num, int scalar, int carry) {
    assert(scalar >= 0);
    if (num == NULL && carry == 0) return;
    int prod = dest->val + carry;
    if (num != NULL) prod += num->val * scalar;

    carry = 0;
    while (prod >= 10) {
        prod -= 10;
        carry += 1;
    }
    while (prod < 0) {
        prod += 10;
        carry -= 1;
    }

    dest->val = prod;
    if (num != NULL) num = num->next;
    if (num == NULL && carry == 0) return;
    scale_digits_into(get_next_digit(dest), num, scalar, carry);
}

void multiply_into(Number *dest, Number *a, Number *b) {
    Digit *dest_dig = dest->first_digit;
    Digit *b_dig = b->first_digit;

    dest->neg = ((a->neg && !b->neg) || (!a->neg && b->neg));

    while (true) {
        scale_digits_into(dest_dig, a->first_digit, b_dig->val, 0);
        b_dig = b_dig->next;
        if (b_dig == NULL) return;
        dest_dig = get_next_digit(dest_dig);
    }
}

Number product(Number *a, Number *b) {
    Number out = new_number(0);
    multiply_into(&out, a, b);
    return out;
}

void test_multiplication(void) {
    // Number a = new_number(10);
    // Number out = new_number(0);
    // scale_digits_into(out.first_digit, a.first_digit, 5, 0);
    // assert(strcmp(format_number(out), "50") == 0);

    {
        Number a = new_number(-10);
        Number out = new_number(0);
        out.neg = a.neg;
        scale_digits_into(out.first_digit, a.first_digit, 5, 0);
        assert(strcmp(format_number(out), "-50") == 0);
    }

    {
        Number a = new_number(72);
        Number b = new_number(91);
        Number out = new_number(0);
        multiply_into(&out, &a, &b);
        assert(strcmp(format_number(out), "6552") == 0);
    }

    {
        Number a = new_number(-4);
        Number b = new_number(-5);
        Number out = product(&a, &b);
        assert(strcmp(format_number(out), "20") == 0);
    }

    {
        Number a = new_number(-4);
        Number b = new_number(5);
        Number out = product(&a, &b);
        assert(strcmp(format_number(out), "-20") == 0);
    }

}

///// printing /////

char *format_number(Number n) {
    int len = 0;
    Digit *node = n.first_digit;
    while (node != NULL) {
        len += 1;
        node = node->next;
    }
    if (n.neg) len += 1;

    char *s = malloc(len + 1);
    if (!s) {
        printf("Failed to format number\n");
        exit(EXIT_FAILURE);
    }
    s[len] = '\0';

    int i = len - 1;
    node = n.first_digit;
    while (node != NULL) {
        assert(i >= 0 && i < len);

        /////
        // if (!(node->val >= 0 && node->val <= 9)) {
        //     printf("\nnode->val: %d\n", node->val);
        // }
        /////

        assert(node->val >= 0 && node->val <= 9);
        s[i] = '0' + node->val;
        node = node->next;
        i -= 1;
    }

    if (n.neg) s[0] = '-';

    return s;
}

void debug_number(Number n) {
    printf(n.neg ? "(neg) " : "(pos) ");

    Digit *node = n.first_digit;
    printf("[ ");
    while (node != NULL) {
        printf("%d ", node->val);
        node = node->next;
    }
    printf("]\n");
}

void print_number(Number n) {
    char *s = format_number(n);
    printf("%s\n", s);
    free(s);
}

///// Problem 1007

typedef struct LinearCombo {
    Number a;
    Number b;
    Number n;
} LinearCombo;

LinearCombo new_linear_combo(Number a, Number b, Number n) {
    return (LinearCombo){ .a = a, .b = b, .n = n };
}

// struct LinearCombo *new_linear_combo(Number a, Number b, Number n) {
//     struct LinearCombo *LinearCombo = malloc(sizeof(*LinearCombo));
//     *LinearCombo = (struct LinearCombo){ .a = a, .b = b, .n = n };
//     return LinearCombo;
// }

void subtract_product_from(Number *dest, Number *a, Number *b) {
    Number prod = product(a, b);
    subtract_mut(dest, &prod);
    free_number(prod);
}

int validate_number(Number *num) {
    Digit *digit = num->first_digit;
    while (digit != NULL) {
        if (digit->val < 0 || digit->val >= 10) {
            printf("invalid digit: %d\n", digit->val);
            return 1;
            // exit(EXIT_FAILURE);
        }
        digit = digit->next;
    }
    return 0;
}

LinearCombo compute_linear_combo(int buflen, LinearCombo combos[]) {

    // Note: if buflen == 3, number of elements = 2

    Number *buf = malloc(buflen * sizeof(Number));
    for (int i = 0; i < buflen; i++) buf[i] = new_number(0);

    Number n = new_number(0);
    for (int i = 0; i < buflen - 2; i++) {
        int j = buflen - 3 - i;

        Number ni = combos[i].n;
        // debug_number(ni);
        Number nj = combos[j].n;
        // debug_number(nj);
        Number ai = combos[i].a;
        // debug_number(ai);
        Number aj = combos[j].a;
        // debug_number(aj);
        Number bi = combos[i].b;
        // debug_number(bi);
        Number bj = combos[j].b;
        // debug_number(bj);

        multiply_into(&n, &ni, &nj);

        // buf[0] += ai * nj
        // buf[1] += bi * nj

        // char *log = format_number(buf[0]);

        multiply_into(&buf[0], &ai, &nj);
        // if (validate_number(&buf[0]) == 1) {
        //     printf("caught error: buf[0]\n");
        //     // printf("buf[0] = %s\n", log);
        //     printf("ai = %s\n", format_number(ai));
        //     printf("nj = %s\n", format_number(nj));
        //     printf("multiply_into(&buf[0], &ai, &nj);\n");
        //     printf("buf[0] = ");
        //     debug_number(buf[0]);
        //     exit(EXIT_FAILURE);
        // }
        // free(log);

        multiply_into(&buf[1], &bi, &nj);
        // if (validate_number(&buf[1]) == 1) {
        //     printf("caught error: buf[1]\n");
        //     exit(EXIT_FAILURE);
        // }
        // assert

        // for (int i = 0; i < buflen; i++) debug_number(buf[i]);

        // printf("subtract_product_from(%s, %s, %s)\n", format_number(buf[i + 1]), format_number(aj), format_number(ni));
        // printf("subtract_product_from(%s, %s, %s)\n", format_number(buf[i + 2]), format_number(bj), format_number(ni));

        // char *log = format_number(buf[i + 1]);

        // buf[i + 1] -= aj * ni
        // buf[i + 2] -= bj * ni
        subtract_product_from(&buf[i + 1], &aj, &ni);
        // if (validate_number(&buf[i + 1]) == 1) {
        //     printf("caught error: buf[i + 1]\n");
        //     printf("buf[i + 1] = %s\n", log);
        //     printf("aj = %s\n", format_number(aj));
        //     printf("ni = %s\n", format_number(ni));
        //     printf("subtract_product_from(&buf[i + 1], &aj, &ni);\n");
        //     printf("buf[i + 1] = ");
        //     debug_number(buf[i + 1]);
        //     exit(EXIT_FAILURE);
        // }
        // free(log);

        subtract_product_from(&buf[i + 2], &bj, &ni);
        // if (validate_number(&buf[i + 2]) == 1) {
        //     printf("caught error: buf[i + 2]\n");
        //     exit(EXIT_FAILURE);
        // }

        // for (int i = 0; i < buflen; i++) {
        //     printf("buf[%d]: ", i);
        //     debug_number(buf[i]);
        // }
    }


    // if (buflen == 9) {
    //     for (int i = 0; i < buflen; i++) {
    //         printf("buf[%d]: ", i);
    //         debug_number(buf[i]);
    //     }
    //
    //     // printf("buf: ");
    //     // for (int i = 0; i < buflen; i++) printf("%s ", format_number(buf[i]));
    //     // printf("\n");
    // }

    // reduce buf
    for (int i = buflen - 1; i > 1; i--) {
        add_mut(&buf[i - 2], &buf[i]);
        add_mut(&buf[i - 1], &buf[i]);
        free_number(buf[i]);
    }

    // if (buflen == 9) {
    //     printf("a: %s, b: %s, n: %s\n", format_number(buf[0]), format_number(buf[1]), format_number(n));
    // }

    LinearCombo new_combo = new_linear_combo(buf[0], buf[1], n);

    free(buf);

    return new_combo;
}

// int main(int argc, char **argv) {
//     if (argc > 1 && strcmp(argv[1], "--test") == 0) {
//         test_addition();
//         test_subtraction();
//         test_multiplication();
//         printf("Tests passed\n");
//         return 0;
//     }
//
//     LinearCombo combos[11];
//
//     // n = 3, num elements = 4, buflen = 5
//     combos[0] = new_linear_combo(new_number(1), new_number(0), new_number(1));
//     for (int i = 1; i <= 10; i++) {
//         combos[i] = compute_linear_combo(i + 2, combos);
//         printf("combos[%d]: { a: %s, b: %s, n: %s }\n", i, format_number(combos[i].a), format_number(combos[i].b), format_number(combos[i].n));
//     }
//     // combos[2] = compute_linear_combo(4, combos);
//     // combos[3] = compute_linear_combo(5, combos); // n = 3
//     // printf("combos[3].b: %s\n", format_number(combos[3].b));
//     //
//     // for (int i = 4; i <= 10; i++) {
//     //     combos[i] = compute_linear_combo(i + 2, combos);
//     // }
//     // // int i = 7;
//     // printf("all fine\n");
//     // // combos[i] = compute_linear_combo(i + 2, combos);
//     // printf("combos[10].b: %s\n", format_number(combos[10].b));
//     // combos[3] = compute_linear_combo(5, combos);
//
//     // int buflen = 3; // number of elements + 1
//     // Number *buf = malloc(buflen * sizeof(Number));
//     // for (int i = 0; i < buflen; i++) buf[i] = new_number(0);
//     //
//     // Number n = new_number(0);
//     // int i = 0;
//     // int j = buflen - 3 - i;
//     //
//     // Number *ni = &combos[i]->n;
//     // Number *nj = &combos[j]->n;
//     // Number *ai = &combos[i]->a;
//     // Number *aj = &combos[j]->a;
//     // Number *bi = &combos[i]->b;
//     // Number *bj = &combos[j]->b;
//     //
//     // multiply_into(&n, ni, nj);
//     //
//     // // buf[0] += ai * nj
//     // // buf[1] += bi * nj
//     // multiply_into(&buf[0], ai, nj);
//     // multiply_into(&buf[1], bi, nj);
//     //
//     // // buf[i + 1] -= aj * ni
//     // // buf[i + 2] -= bj * ni
//     // Number temp = new_number(0);
//     // multiply_into(&temp, aj, ni);
//     // subtract_mut(&buf[i + 1], &temp);
//     // free_number(temp);
//     // temp = new_number(0);
//     // multiply_into(&temp, bj, ni);
//     // subtract_mut(&buf[i + 2], &temp);
//     // free_number(temp);
//     //
//     // combos[buflen - 2] = new_linear_combo(buf[0], buf[1], n);
//     // printf("a: %s, b: %s, n: %s\n", format_number(buf[0]), format_number(buf[1]), format_number(n));
//     //
//     // printf("buf: ");
//     // for (int i = 0; i < buflen; i++) {
//     //     printf("%s ", format_number(buf[i]));
//     // }
//     // printf("\n");
//
//     return 0;
// }
