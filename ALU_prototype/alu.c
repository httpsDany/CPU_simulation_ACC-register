#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int XOR_gate(int a, int b);
int AND_gate(int a, int b);
void half_adder(int a, int b, int *sum, int *carry);
void full_adder(int a, int b, int cin, int *sum, int *cout);
int hex_to_binary(char hex, int *binary);
void print_binary(int *binary, int size);
void add_binary_numbers(int *a, int *b, int *result, int *overflow);

int main() {
    char hex1[3], hex2[3];
    int binary1[8] = {0}, binary2[8] = {0}, result[8] = {0};
    int overflow = 0;
    int valid_input = 0;

    printf("=== 8-Bit Custom ALU Simulation ===\n");
    printf("Using XOR, AND gates, Half Adders, and Full Adders\n\n");

    // Get first hexadecimal input
    while (!valid_input) {
        printf("Enter first 8-bit hexadecimal number (00-FF): ");
        scanf("%2s", hex1);
        
        if (strlen(hex1) != 2) {
            printf("Error: Please enter exactly 2 hexadecimal digits.\n");
            continue;
        }
        
        valid_input = 1;
        for (int i = 0; i < 2; i++) {
            if (!isxdigit(hex1[i])) {
                printf("Error: '%c' is not a valid hexadecimal digit.\n", hex1[i]);
                valid_input = 0;
                break;
            }
        }
    }

    valid_input = 0;
    // Get second hexadecimal input
    while (!valid_input) {
        printf("Enter second 8-bit hexadecimal number (00-FF): ");
        scanf("%2s", hex2);
        
        if (strlen(hex2) != 2) {
            printf("Error: Please enter exactly 2 hexadecimal digits.\n");
            continue;
        }
        
        valid_input = 1;
        for (int i = 0; i < 2; i++) {
            if (!isxdigit(hex2[i])) {
                printf("Error: '%c' is not a valid hexadecimal digit.\n", hex2[i]);
                valid_input = 0;
                break;
            }
        }
    }

    // Convert hexadecimal to binary
    printf("\nConverting hexadecimal to binary...\n");
    
    // Convert first hex digit (most significant 4 bits)
    if (!hex_to_binary(hex1[0], &binary1[0])) {
        printf("Error: Invalid hexadecimal digit '%c'\n", hex1[0]);
        return 1;
    }
    // Convert second hex digit (least significant 4 bits)
    if (!hex_to_binary(hex1[1], &binary1[4])) {
        printf("Error: Invalid hexadecimal digit '%c'\n", hex1[1]);
        return 1;
    }

    // Convert first hex digit (most significant 4 bits)
    if (!hex_to_binary(hex2[0], &binary2[0])) {
        printf("Error: Invalid hexadecimal digit '%c'\n", hex2[0]);
        return 1;
    }
    // Convert second hex digit (least significant 4 bits)
    if (!hex_to_binary(hex2[1], &binary2[4])) {
        printf("Error: Invalid hexadecimal digit '%c'\n", hex2[1]);
        return 1;
    }

    // Display the binary numbers
    printf("First number (binary):  ");
    print_binary(binary1, 8);
    printf("Second number (binary): ");
    print_binary(binary2, 8);

    // Perform addition using full adders
    printf("\nPerforming 8-bit addition using full adders...\n");
    add_binary_numbers(binary1, binary2, result, &overflow);

    // Display the result
    printf("Result (binary):        ");
    print_binary(result, 8);

    if (overflow) {
        printf("ERROR: Overflow detected! The result exceeds 8 bits.\n");
        printf("The addition cannot be represented in 8 bits.\n");
    } else {
        // Convert binary result back to decimal for display
        int decimal_result = 0;
        for (int i = 0; i < 8; i++) {
            decimal_result += result[i] * (1 << (7 - i));
        }
        printf("Result (decimal):       %d\n", decimal_result);
    }

    return 0;
}

// XOR gate implementation
int XOR_gate(int a, int b) {
    return (a && !b) || (!a && b);
}

// AND gate implementation
int AND_gate(int a, int b) {
    return a && b;
}

// Half adder implementation using XOR and AND gates
void half_adder(int a, int b, int *sum, int *carry) {
    *sum = XOR_gate(a, b);
    *carry = AND_gate(a, b);
}

// Full adder implementation using half adders
void full_adder(int a, int b, int cin, int *sum, int *cout) {
    int sum1, carry1, carry2;
    
    // First half adder
    half_adder(a, b, &sum1, &carry1);
    
    // Second half adder
    half_adder(sum1, cin, sum, &carry2);
    
    // OR gate for final carry out (using De Morgan's law with AND and NOT)
    *cout = AND_gate(!AND_gate(!carry1, !carry2), 1); // Equivalent to carry1 OR carry2
}

// Convert hexadecimal digit to 4-bit binary
int hex_to_binary(char hex, int *binary) {
    int value;
    
    if (hex >= '0' && hex <= '9') {
        value = hex - '0';
    } else if (hex >= 'A' && hex <= 'F') {
        value = hex - 'A' + 10;
    } else if (hex >= 'a' && hex <= 'f') {
        value = hex - 'a' + 10;
    } else {
        return 0; // Invalid hexadecimal digit
    }
    
    // Convert to 4-bit binary (MSB first)
    for (int i = 0; i < 4; i++) {
        binary[i] = (value >> (3 - i)) & 1;
    }
    
    return 1;
}

// Print binary array
void print_binary(int *binary, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d", binary[i]);
        if ((i + 1) % 4 == 0 && i != size - 1) {
            printf(" ");
        }
    }
    printf("\n");
}

// Add two 8-bit binary numbers using full adders
void add_binary_numbers(int *a, int *b, int *result, int *overflow) {
    int carry = 0;
    
    // Add from LSB to MSB (right to left)
    for (int i = 7; i >= 0; i--) {
        full_adder(a[i], b[i], carry, &result[i], &carry);
    }
    
    *overflow = carry; // Final carry indicates overflow
}
