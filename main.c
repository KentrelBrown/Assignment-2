#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

// bring in the function prototypes from convert.c
void oct_to_bin(const char *oct, char *out);
void oct_to_hex(const char *oct, char *out);
void hex_to_bin(const char *hex, char *out);
void to_sign_magnitude(int32_t n, char *out);
void to_ones_complement(int32_t n, char *out);
void to_twos_complement(int32_t n, char *out);

// struct to hold one test
typedef struct {
    char function_name[50];
    char input[100];
    char expected[200];
} TestCase;

int main() {
    FILE *f = fopen("A2_tests.txt", "r");
    if (!f) {
        printf("Could not open test file!\n");
        return 1;
    }

    char line[300];
    int test_num = 1;
    int passed = 0;
    int total = 0;

    while (fgets(line, sizeof(line), f)) {
        // skip comments (#) and empty lines
        if (line[0] == '#' || line[0] == '\n') continue;

        TestCase test;
        char input2[100] = "";

        // try reading 3 or 4 tokens (for signed functions we need an int input)
        int parts = sscanf(line, "%s %s %s",
                           test.function_name,
                           test.input,
                           test.expected);

        if (parts < 3) continue; // not a valid test line

        char actual[300] = "";

        if (strcmp(test.function_name, "oct_to_bin") == 0) {
            oct_to_bin(test.input, actual);
        } else if (strcmp(test.function_name, "oct_to_hex") == 0) {
            oct_to_hex(test.input, actual);
        } else if (strcmp(test.function_name, "hex_to_bin") == 0) {
            hex_to_bin(test.input, actual);
        } else if (strcmp(test.function_name, "to_sign_magnitude") == 0) {
            int32_t n = atoi(test.input);
            to_sign_magnitude(n, actual);
        } else if (strcmp(test.function_name, "to_ones_complement") == 0) {
            int32_t n = atoi(test.input);
            to_ones_complement(n, actual);
        } else if (strcmp(test.function_name, "to_twos_complement") == 0) {
            int32_t n = atoi(test.input);
            to_twos_complement(n, actual);
        }

        total++;
        if (strcmp(actual, test.expected) == 0) {
            printf("Test %d: %s(%s) -> Expected: %s, Got: %s [PASS]\n",
                   test_num, test.function_name, test.input,
                   test.expected, actual);
            passed++;
        } else {
            printf("Test %d: %s(%s) -> Expected: %s, Got: %s [FAIL]\n",
                   test_num, test.function_name, test.input,
                   test.expected, actual);
        }
        test_num++;
    }

    fclose(f);

    printf("Summary: %d/%d tests passed\n", passed, total);
    return 0;
}
