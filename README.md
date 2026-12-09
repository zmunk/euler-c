Bismillaahirrahmaanirraheem.
In the name of Allah, the most Gracious, the most Merciful.

# Running a problem solution
```bash
mise problem 000 [--debug]

# To just build the project without running it:
mise build 000 [--debug]

# The --debug flag builds it in debug mode, which displays additional logs
```
# Running tests
```bash
mise problem 1007 --test
```
```c
int main(int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) {
        test_addition();
        test_subtraction();
        test_multiplication();
        printf("Tests passed\n");
        return 0;
    }

    // normal program logic

    return 0;
}
```
