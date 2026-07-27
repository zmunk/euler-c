#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Sample input:
// 3
// 7 4
// 2 4 6
// 8 5 9 3

int main(void) {
    int max_arr[15] = {0};

    FILE *f = fopen("inputs/018.txt", "r");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }

    int vals[15] = {0}; // on each iteration stores the values for current line

    char line[64];
    while (fgets(line, sizeof(line), f) != NULL) {

        // parse line into numbers
        int i = 0;
        char *endptr;
        char *token = strtok(line, " ");
        while (token != NULL) {
            vals[i] = strtol(token, &endptr, 10);;
            token = strtok(NULL, " ");
            i++;
        }

#ifdef DEBUG
        printf("     [ ");
        for (int i = 0; i < 15; i++) printf("%d ", vals[i]);
        printf("]\n");
#endif

        for (int j = i-1; j >= 0; j--) {
#ifdef DEBUG
            printf("j: %d\n", j);
#endif
            if (j > 0) {
                if (max_arr[j - 1] > max_arr[j]) {
                    max_arr[j] = max_arr[j - 1] + vals[j];
                } else {
                    max_arr[j] = max_arr[j] + vals[j];
                }
            } else {
                max_arr[j] = max_arr[j] + vals[j];
            }
        }
#ifdef DEBUG
        printf("max: [ ");
        for (int i = 0; i < 15; i++) printf("%d ", max_arr[i]);
        printf("]\n");
#endif
    }

    int max = 0;
    for (int i = 0; i < 15; i++) {
        if (max_arr[i] > max) max = max_arr[i];
    }
    printf("%d\n", max);
}
