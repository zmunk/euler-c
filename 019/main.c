#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

// 1900-01-01 = mon
/* monday = 0, ..., sunday = 6 */
const char *DAYS_OF_WEEK[] = {"mon", "tue", "wed", "thu", "fri", "sat", "sun"};

int feb(int y) {
    bool is_leap_year = y % 400 == 0 || (y % 100 != 0 && y % 4 == 0);
    if (is_leap_year)
        return 29;
    else
        return 28;
}
int main(void) {
    int y = 1900;
    int m = 0; // jan: 0
    int d = 0; // first day: 0, last day: days_in_month[m] - 1


    int days_in_month[12] = {31, 0, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    days_in_month[1] = feb(y);
    int di = 0;

#ifdef DEBUG
    printf("%d-%02d-%02d: %s\n", y, m + 1, d + 1, DAYS_OF_WEEK[di % 7]);
#endif


    int acc = 0; // count number of sundays on the first of the month between 1901-01-01 and 2000-12-31
    while (true) {
    // for (int i = 0; i < 50; i++) {
        d++;
        di++;
        assert(d <= days_in_month[m]);
        if (d == days_in_month[m]) {
            d = 0;
            m++;

            assert(m <= 12);

            if (m == 12) {
                m = 0;
                y++;

                if (y == 2001) break;

                days_in_month[1] = feb(y);
            }
        }

#ifdef DEBUG
        printf("%d-%02d-%02d: %s\n", y, m + 1, d + 1, DAYS_OF_WEEK[di % 7]);
#endif

        if (y >= 1901 && d == 0 && di % 7 == 6) {
            acc++;
        }

    }
    printf("acc: %d\n", acc);
}
