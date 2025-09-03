#ifndef ALU_H
#define ALU_H

#define BITS 8

// ALU operation opcodes (for the ALU unit)
#define OP_ADD 0x01
#define OP_SUB 0x02
#define OP_AND 0x03
#define OP_OR  0x04
#define OP_XOR 0x05
#define OP_NOT 0x06

// CPU instruction opcodes (for the CPU)
#define OP_ADD_B    0x10  // A = A + B
#define OP_ADD_C    0x11  // A = A + C
#define OP_SUB_B    0x12  // A = A - B
#define OP_SUB_C    0x13  // A = A - C
#define OP_AND_B    0x14  // A = A & B
#define OP_AND_C    0x15  // A = A & C
#define OP_OR_B     0x16  // A = A | B
#define OP_OR_C     0x17  // A = A | C
#define OP_XOR_B    0x18  // A = A ^ B
#define OP_XOR_C    0x19  // A = A ^ C

// Stack operations
#define OP_PUSH_A   0x1A  // Push A to stack
#define OP_PUSH_B   0x1B  // Push B to stack
#define OP_PUSH_C   0x1C  // Push C to stack
#define OP_POP_A    0x1D  // Pop from stack to A
#define OP_POP_B    0x1E  // Pop from stack to B
#define OP_POP_C    0x1F  // Pop from stack to C

// Control flow
#define OP_JMP      0x20  // Jump instruction
#define OP_HLT      0xFF  // Halt instruction

// Function prototypes
int XOR_gate(int a, int b);
int AND_gate(int a, int b);
int OR_gate(int a, int b);
int NOT_gate(int a);
void half_adder(int a, int b, int *sum, int *carry);
void full_adder(int a, int b, int cin, int *sum, int *cout);
int hex_to_binary(char hex, int *binary);
void print_binary(int *binary, int size);
int ALU_execute(unsigned char opcode, char *hex1, char *hex2, int *result_binary, int *overflow);
int validate_hex(char *hex);

#endif
