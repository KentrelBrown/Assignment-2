#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>

// Helper: Convert an unsigned integer into a 32-bit binary string
void to_32bit_binary(uint32_t value, char *out) {
    for (int i = 31; i >= 0; i--) {
        // Check each bit starting from the left (bit 31)
        if ((value >> i) & 1) {
            out[31 - i] = '1';
        } else {
            out[31 - i] = '0';
        }
    }
    out[32] = '\0'; // Add null terminator so it's a valid string
}

// Function 1: Octal to Binary
void oct_to_bin(const char *oct, char *out) {
    out[0] = '\0'; // Start with an empty string

    for (int i = 0; i < strlen(oct); i++) {
        char c = oct[i];
        int digit = c - '0'; // Convert char like '7' into int 7

        // Build 3-bit binary string
        char temp[4];
        temp[0] = (digit & 4) ? '1' : '0'; // 4 = 100 in binary
        temp[1] = (digit & 2) ? '1' : '0'; // 2 = 010 in binary
        temp[2] = (digit & 1) ? '1' : '0'; // 1 = 001 in binary
        temp[3] = '\0';

        strcat(out, temp); // Add this group of 3 bits to result
    }
}

// Function 2: Octal to Hexadecimal
void oct_to_hex(const char *oct, char *out) {
    char bin[200] = "";
    oct_to_bin(oct, bin); // Step 1: Convert octal to binary

    // Step 2: Pad binary so its length is a multiple of 4
    int len = strlen(bin);
    int pad = (4 - (len % 4)) % 4; // how many 0s needed
    char padded[200] = "";
    for (int i = 0; i < pad; i++) strcat(padded, "0"); // add leading zeros
    strcat(padded, bin);

    // Step 3: Convert each group of 4 bits into a hex digit
    out[0] = '\0';
    for (int i = 0; i < strlen(padded); i += 4) {
        int value = 0;
        for (int j = 0; j < 4; j++) {
            value = value * 2 + (padded[i + j] - '0');
        }
        if (value < 10) {
            char digit[2] = { (char)('0' + value), '\0' };
            strcat(out, digit);
        } else {
            char digit[2] = { (char)('A' + (value - 10)), '\0' };
            strcat(out, digit);
        }
    }
}

// Function 3: Hexadecimal to Binary
void hex_to_bin(const char *hex, char *out) {
    out[0] = '\0'; // start empty

    for (int i = 0; i < strlen(hex); i++) {
        char c = hex[i];
        int value;

        // Step 1: Turn hex character into its integer value
        if (c >= '0' && c <= '9') value = c - '0';
        else if (c >= 'A' && c <= 'F') value = 10 + (c - 'A');
        else if (c >= 'a' && c <= 'f') value = 10 + (c - 'a');
        else value = 0; // fallback (invalid input)

        // Step 2: Build 4-bit binary string
        char temp[5];
        temp[0] = (value & 8) ? '1' : '0';
        temp[1] = (value & 4) ? '1' : '0';
        temp[2] = (value & 2) ? '1' : '0';
        temp[3] = (value & 1) ? '1' : '0';
        temp[4] = '\0';

        strcat(out, temp); // add to result
    }
}

// Function 4: Sign Magnitude
void to_sign_magnitude(int32_t n, char *out) {
    if (n >= 0) {
        // Just show binary as-is
        to_32bit_binary((uint32_t)n, out);
    } else {
        // Get magnitude of negative number
        uint32_t mag = (uint32_t)(-n);
        to_32bit_binary(mag, out);
        out[0] = '1'; // set sign bit to 1
    }
}

// Function 5: One's Complement
void to_ones_complement(int32_t n, char *out) {
    if (n >= 0) {
        to_32bit_binary((uint32_t)n, out);
    } else {
        // Step 1: Get positive representation
        uint32_t mag = (uint32_t)(-n);
        char temp[33];
        to_32bit_binary(mag, temp);

        // Step 2: Flip every bit
        for (int i = 0; i < 32; i++) {
            out[i] = (temp[i] == '0') ? '1' : '0';
        }
        out[32] = '\0';
    }
}


// Function 6: Two's Complement
void to_twos_complement(int32_t n, char *out) {
    uint32_t bits = (uint32_t)n; // reinterpret the signed int
    to_32bit_binary(bits, out);  // print its bit pattern
}
