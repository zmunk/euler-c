#include <stdio.h>
#include <string.h>

// print string and return number of characters;
int printcnt(char s[]) {
#ifdef DEBUG
    printf("%s", s);
#endif
    return strlen(s);
}

int main(void) {
    int acc = 0;

    for (int i = 1; i <= 1000; i++) {
#ifdef DEBUG
        printf("%d ", i);
#endif

        if (i / 1000 == 1) acc += printcnt("onethousand");

        if (i / 100 == 1) acc += printcnt("onehundred");
        if (i / 100 == 2) acc += printcnt("twohundred");
        if (i / 100 == 3) acc += printcnt("threehundred");
        if (i / 100 == 4) acc += printcnt("fourhundred");
        if (i / 100 == 5) acc += printcnt("fivehundred");
        if (i / 100 == 6) acc += printcnt("sixhundred");
        if (i / 100 == 7) acc += printcnt("sevenhundred");
        if (i / 100 == 8) acc += printcnt("eighthundred");
        if (i / 100 == 9) acc += printcnt("ninehundred");

        if (i > 100 && i % 100 > 0) acc += printcnt("and");

        if (i % 100 == 1) acc += printcnt("one");
        else if (i % 100 == 2) acc += printcnt("two");
        else if (i % 100 == 3) acc += printcnt("three");
        else if (i % 100 == 4) acc += printcnt("four");
        else if (i % 100 == 5) acc += printcnt("five");
        else if (i % 100 == 6) acc += printcnt("six");
        else if (i % 100 == 7) acc += printcnt("seven");
        else if (i % 100 == 8) acc += printcnt("eight");
        else if (i % 100 == 9) acc += printcnt("nine");
        else if (i % 100 == 10) acc += printcnt("ten");
        else if (i % 100 == 11) acc += printcnt("eleven");
        else if (i % 100 == 12) acc += printcnt("twelve");
        else if (i % 100 == 13) acc += printcnt("thirteen");
        else if (i % 100 == 14) acc += printcnt("fourteen");
        else if (i % 100 == 15) acc += printcnt("fifteen");
        else if (i % 100 == 16) acc += printcnt("sixteen");
        else if (i % 100 == 17) acc += printcnt("seventeen");
        else if (i % 100 == 18) acc += printcnt("eighteen");
        else if (i % 100 == 19) acc += printcnt("nineteen");
        else if (i % 100 >= 20) {
            if (i % 100 <= 29) acc += printcnt("twenty");
            else if (i % 100 <= 39) acc += printcnt("thirty");
            else if (i % 100 <= 49) acc += printcnt("forty");
            else if (i % 100 <= 59) acc += printcnt("fifty");
            else if (i % 100 <= 69) acc += printcnt("sixty");
            else if (i % 100 <= 79) acc += printcnt("seventy");
            else if (i % 100 <= 89) acc += printcnt("eighty");
            else acc += printcnt("ninety");

            if (i % 10 == 1) acc += printcnt("one");
            else if (i % 10 == 2) acc += printcnt("two");
            else if (i % 10 == 3) acc += printcnt("three");
            else if (i % 10 == 4) acc += printcnt("four");
            else if (i % 10 == 5) acc += printcnt("five");
            else if (i % 10 == 6) acc += printcnt("six");
            else if (i % 10 == 7) acc += printcnt("seven");
            else if (i % 10 == 8) acc += printcnt("eight");
            else if (i % 10 == 9) acc += printcnt("nine");
        }

#ifdef DEBUG
        printf("\n");
#endif
    }

    printf("acc: %d\n", acc); // 21124
    return 0;
}
