#include <stdio.h>
#include <math.h>

int get_column(int col) {
    FILE *f = fopen("inputs/013.txt", "r");
    if (f == NULL) {
        perror("fopen");   // prints the error reason
        return -1;
    }

    char line[64];
    int acc = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
        char *p = line;
        if (p[col] < '0' || p[col] > '9') {
            printf("invalid digit: %c\n", p[col]);
            fclose(f);
            return -1;
        }
        acc += p[col] - '0';
    }

    fclose(f);

    return acc;
}

int main(void) {
    long int acc = 0;

    int shift = 10;

    int col = 0;
    long int colsum = 1;
    while (colsum > 0) {
        colsum = get_column(col);
        if (colsum == -1) return 1;
        if (shift >= col) {
            for (int i = 0; i < shift - col; i++) {
                colsum *= 10;
            }
        } else {
            for (int i = 0; i < col - shift; i++) {
                colsum /= 10;
            }
        }
        acc += colsum;
        col += 1;
    }

    // get first 10 digits
    char s[20];
    snprintf(s, sizeof(s), "%ld", acc);
    s[10] = '\0';
    printf("s: %s\n", s);
}

