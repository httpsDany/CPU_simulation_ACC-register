#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "alu.h"

// Basic gate implementations
int XOR_gate(int a, int b) {
    return (a && !b) || (!a && b);
}

int AND_gate(int a, int b) {
    return a && b;
}

int OR_gate(int a, int b) {
    return a || b;
}

int NOT_gate(int a) {
    return !a;
}

// Half adder implementation
void half_adder(int a, int b, int *sum, int *carry) {
    *sum = XOR_gate(a, b);
    *carry = AND_gate(a, b);
}

// Full adder implementation
void full_adder(int a, int b, int cin, int *sum, int *cout) {
    int sum1, carry1, carry2;
    half_adder(a, b, &sum1, &carry1);
    half_adder(sum1, cin, sum, &carry2);
    *cout = OR_gate(carry1, carry2);
}

// Convert hexadecimal digit to 4-bit binary
int hex_to_binary(char hex, int *binary) {
    int value;
    
    if (hex >= '0' && hex <= '9') value = hex - '0';
    else if (hex >= 'A' && hex <= 'F') value = hex - 'A' + 10;
    else if (hex >= 'a' && hex <= 'f') value = hex - 'a' + 10;
    else return 0;
    
    for (int i = 0; i < 4; i++) {
        binary[i] = (value >> (3 - i)) & 1;
    }
    return 1;
}

// Print binary array
void print_binary(int *binary, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d", binary[i]);
        if ((i + 1) % 4 == 0 && i != size - 1) printf(" ");
    }
}

// Validate hexadecimal string
int validate_hex(char *hex) {
    return (strlen(hex) == 2 && isxdigit(hex[0]) && isxdigit(hex[1]));
}

// ADD operation
static int op_ADD(char *hex1, char *hex2, int *result_binary, int *overflow) {
    int binary1[BITS] = {0}, binary2[BITS] = {0};
    
    if (!hex_to_binary(hex1[0], &binary1[0]) || !hex_to_binary(hex1[1], &binary1[4]) ||
        !hex_to_binary(hex2[0], &binary2[0]) || !hex_to_binary(hex2[1], &binary2[4])) {
        return 0;
    }
    
    int carry = 0;
    for (int i = BITS - 1; i >= 0; i--) {
        full_adder(binary1[i], binary2[i], carry, &result_binary[i], &carry);
    }
    *overflow = carry;
    return 1;
}

// SUB operation (using 2's complement)
static int op_SUB(char *hex1, char *hex2, int *result_binary, int *overflow) {
    int binary1[BITS] = {0}, binary2[BITS] = {0};
    
    // Convert both numbers to binary
    if (!hex_to_binary(hex1[0], &binary1[0]) || !hex_to_binary(hex1[1], &binary1[4]) ||
        !hex_to_binary(hex2[0], &binary2[0]) || !hex_to_binary(hex2[1], &binary2[4])) {
        return 0;
    }
    
    // Calculate A - B using 2's complement method
    int borrow = 0; // This will track borrow
    
    for (int i = BITS - 1; i >= 0; i--) {
        // Calculate result bit: A - B - borrow
        int diff = binary1[i] - binary2[i] - borrow;
        
        if (diff < 0) {
            result_binary[i] = 1; // Set result bit
            borrow = 1;           // Need to borrow
        } else {
            result_binary[i] = diff;
            borrow = 0;
        }
    }
    
    *overflow = borrow; // Set overflow to 1 if borrow occurred
    return 1;
}

// AND operation
static int op_AND(char *hex1, char *hex2, int *result_binary, int *overflow) {
    int binary1[BITS] = {0}, binary2[BITS] = {0};
    
    if (!hex_to_binary(hex1[0], &binary1[0]) || !hex_to_binary(hex1[1], &binary1[4]) ||
        !hex_to_binary(hex2[0], &binary2[0]) || !hex_to_binary(hex2[1], &binary2[4])) {
        return 0;
    }
    
    for (int i = 0; i < BITS; i++) {
        result_binary[i] = AND_gate(binary1[i], binary2[i]);
    }
    *overflow = 0;
    return 1;
}

// OR operation
static int op_OR(char *hex1, char *hex2, int *result_binary, int *overflow) {
    int binary1[BITS] = {0}, binary2[BITS] = {0};
    
    if (!hex_to_binary(hex1[0], &binary1[0]) || !hex_to_binary(hex1[1], &binary1[4]) ||
        !hex_to_binary(hex2[0], &binary2[0]) || !hex_to_binary(hex2[1], &binary2[4])) {
        return 0;
    }
    
    for (int i = 0; i < BITS; i++) {
        result_binary[i] = OR_gate(binary1[i], binary2[i]);
    }
    *overflow = 0;
    return 1;
}

// XOR operation
static int op_XOR(char *hex1, char *hex2, int *result_binary, int *overflow) {
    int binary1[BITS] = {0}, binary2[BITS] = {0};
    
    if (!hex_to_binary(hex1[0], &binary1[0]) || !hex_to_binary(hex1[1], &binary1[4]) ||
        !hex_to_binary(hex2[0], &binary2[0]) || !hex_to_binary(hex2[1], &binary2[4])) {
        return 0;
    }
    
    for (int i = 0; i < BITS; i++) {
        result_binary[i] = XOR_gate(binary1[i], binary2[i]);
    }
    *overflow = 0;
    return 1;
}

// NOT operation
static int op_NOT(char *hex1, char *hex2, int *result_binary, int *overflow) {
    int binary1[BITS] = {0};
    
    if (!hex_to_binary(hex1[0], &binary1[0]) || !hex_to_binary(hex1[1], &binary1[4])) {
        return 0;
    }
    
    for (int i = 0; i < BITS; i++) {
        result_binary[i] = NOT_gate(binary1[i]);
    }
    *overflow = 0;
    return 1;
}

// Main ALU execution function
int ALU_execute(unsigned char opcode, char *hex1, char *hex2, int *result_binary, int *overflow) {
    if (!validate_hex(hex1)) return 0;
    
    switch (opcode) {
        case OP_ADD:
            return op_ADD(hex1, hex2, result_binary, overflow);
        case OP_SUB:
            return op_SUB(hex1, hex2, result_binary, overflow);
        case OP_AND:
            return op_AND(hex1, hex2, result_binary, overflow);
        case OP_OR:
            return op_OR(hex1, hex2, result_binary, overflow);
        case OP_XOR:
            return op_XOR(hex1, hex2, result_binary, overflow);
        case OP_NOT:
            return op_NOT(hex1, hex2, result_binary, overflow);
        default:
            printf("Unknown ALU opcode: 0x%02X\n", opcode);
            return 0;
    }
}
