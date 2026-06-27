#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>

int parse_grid(int numcols, int numrows, int nums[numrows][numcols]) {
    FILE *f = fopen("inputs/011.txt", "r");
    if (f == NULL) {
        perror("fopen");   // prints the error reason
        return 1;
    }

    char line[64];
    int row = 0;
    while (fgets(line, sizeof(line), f) != NULL) {
        char *p = line;

        int col = 0;

        while (1) {

            char *end;

            // e.g. parsing " 34 ..."
            // p starts on the first space, and consumes characters until it cannot parse anymore, (" 34")
            // 'end' is set to " " (the space after 34), i.e. the first char it couldn't parse
            // it then parses " 34" to 34 and sets n = 34
            // 10 means base-10
            int n = (int)strtol(p, &end, 10);

            // if parsing "\n", then p remains on "\n" and end is also set to "\n", so we are done parsing
            if (end == p) break;

            nums[row][col++] = n;
            p = end;
        }

        assert(col == numcols);

#ifdef DEBUG
        printf("[");
        for (int i = 0; i < col; i++) printf(" %2d", nums[row][i]);
        printf(" ]\n");
#endif

        row += 1;
    }

    assert(row == numrows);

    fclose(f);
    return 0;
}

int main(void) {

    int numrows = 20;
    int numcols = 20;
    int nums[numrows][numcols];
    if (parse_grid(numrows, numcols, nums) != 0) return 1;

    int winlen = 4;
    int max = 0;

    // horizontal
#ifdef DEBUG
    printf("horizontal\n");
#endif
    for (int row = 0; row < numrows; row++) {
        int acc = 1;
        int win = 0;
        for (int i = 0; i < numcols; i++) {
            if (nums[row][i] == 0) {
                acc = 1;
                win = 0;
                continue;
            }
            acc *= nums[row][i];
            win += 1;

            if (win > winlen) {
                assert(win == winlen +1);

                acc /= nums[row][i - winlen];
                win -= 1;
            }

            if (win == winlen && acc > max) {
                max = acc;
#ifdef DEBUG
                printf("max: %d\n", max);
#endif
            }
        }
    }

    // vertical
#ifdef DEBUG
    printf("vertical\n");
#endif
    for (int col = 0; col < numcols; col++) {
        int acc = 1;
        int win = 0;
        for (int i = 0; i < numrows; i++) {
            if (nums[i][col] == 0) {
                acc = 1;
                win = 0;
                continue;
            }
            acc *= nums[i][col];
            win += 1;

            if (win > winlen) {
                assert(win == winlen +1);

                acc /= nums[i - winlen][col];
                win -= 1;
            }

            if (win == winlen && acc > max) {
                max = acc;
#ifdef DEBUG
                printf("max: %d\n", max);
#endif
            }
        }
    }

#ifdef DEBUG
    printf("diagonals (1) \n");
#endif
    int startrow, startcol;

    // diagonal (top left to bottom right)
    for (int m = -(numrows - 1); m < numcols; m++) {
        if (m < 0) {
            // starting from left edge
            startrow = -m;
            startcol = 0;
        } else {
            // starting from top edge
            startrow = 0;
            startcol = m;
        }
        int acc = 1;
        int win = 0;

        int i = 0;
        while (1) {
            int row = startrow + i;
            int col = startcol + i;
            if (row >= numrows || col >= numcols) break;

            if (nums[row][col] == 0) {
                acc = 1;
                win = 0;
            } else {

                acc *= nums[row][col];
                win += 1;

                if (win > winlen) {
                    assert(win == winlen + 1);
                    acc /= nums[row - winlen][col - winlen];
                    win -= 1;
                }

                if (win == winlen && acc > max) {
                    max = acc;
#ifdef DEBUG
                    printf("max: %d\n", max);
#endif
                }
            }

            i++;
        }
    }

#ifdef DEBUG
    printf("diagonals (2) \n");
#endif
    // diagonal (bottom left to top right)
    for (int m = 0; m < numrows + numcols - 1; m++) {
        if (m < numrows) {
            // starting from left edge
            startrow = m;
            startcol = 0;
        } else {
            // starting from bottom edge
            startrow = numrows - 1;
            startcol = m - (numrows - 1);
        }
        assert(startcol < numcols);
        int acc = 1;
        int win = 0;

        int i = 0;
        while (1) {
            int row = startrow - i;
            int col = startcol + i;
            if (row < 0 || col >= numcols) break;

            if (nums[row][col] == 0) {
                acc = 1;
                win = 0;
            } else {

                acc *= nums[row][col];
                win += 1;

                if (win > winlen) {
                    assert(win == winlen + 1);
                    acc /= nums[row + winlen][col - winlen];
                    win -= 1;
                }

                if (win == winlen && acc > max) {
                    max = acc;
#ifdef DEBUG
                    printf("max: %d\n", max);
#endif
                }
            }

            i++;
        }
    }
    printf("%d\n", max);
}

