#include <assert.h>
#include <stdio.h>

int cycle_length(int denom) {

    int hare = 1;
    int tort = 1;

    while (1) {
        assert(hare < denom);

        hare = (hare * 10) % denom;
        if (hare == 0) return 0;
        hare = (hare * 10) % denom;
        if (hare == 0) return 0;


        assert(tort < denom);

        tort = (tort * 10) % denom;

#ifdef DEBUG
        printf("hare: %d, tort: %d\n", hare, tort);
#endif

        if (hare == tort) break;
    }

    tort = (tort * 10) % denom;

    int i = 1;
    while (tort != hare) {
        tort = (tort * 10) % denom;
        i++;
    }
    return i;

}

int main(void) {

    assert(cycle_length(7) == 6);

    int max_cycle_len = 0;
    int dmax;
    for (int denom = 2; denom < 1000; denom++) {
        int c = cycle_length(denom);
#ifdef DEBUG
        printf("cycle_length(%d): %d\n", denom, c);
#endif
        if (c > max_cycle_len) {
            max_cycle_len = c;
            dmax = denom;
        }
    }
#ifdef DEBUG
    printf("max_cycle_len: %d\n", max_cycle_len);
#endif
    printf("dmax: %d\n", dmax);

}
