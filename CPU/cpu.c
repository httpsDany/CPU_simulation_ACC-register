#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../ALU/alu.h"

// Define a struct for the 1-bit variables
typedef struct {
    bool S;  // Sign flag
    bool Z;  // Zero flag  
    bool P;  // Parity flag
    bool CY; // Carry flag
} Flags;

// Define the main structure for the system
typedef struct {
    uint8_t A;          // Accumulator
    uint8_t B;          // General purpose register
    uint8_t C;          // General purpose register  
    uint8_t D;          // General purpose register
    uint8_t E;          // General purpose register
    uint8_t H;          // General purpose register
    uint8_t L;          // General purpose register
    Flags flags;        // 1-bit flags (S, Z, P, CY)
    uint16_t programCounter; // 14-bit Program Counter (masked with 0x3FFF)
    uint16_t stackPointer;   // 14-bit Stack Pointer (masked with 0x3FFF)
    uint8_t memory[16384];   // 16 KB Memory
    uint8_t instructionReg;  // 8-bit Instruction Register
} System;

// Function prototypes
void initialize_system(System *cpu);
void fetch_instruction(System *cpu);
void execute_instruction(System *cpu);
void update_flags(System *cpu, uint8_t result, bool carry);
void push_stack(System *cpu, uint8_t value);
uint8_t pop_stack(System *cpu);
void display_registers(System *cpu);
void display_memory(System *cpu, uint16_t address, int count);
char* get_opcode_name(uint8_t opcode);

void initialize_system(System *cpu) {
    memset(cpu, 0, sizeof(System));
    cpu->stackPointer = 0x3FFF; // Stack starts at top of memory
    cpu->programCounter = 0x0000; // Start execution at address 0
}

void fetch_instruction(System *cpu) {
    cpu->instructionReg = cpu->memory[cpu->programCounter];
    printf("FETCH: PC=0x%04X, IR=0x%02X (%s)\n", 
           cpu->programCounter, cpu->instructionReg, 
           get_opcode_name(cpu->instructionReg));
}

void execute_instruction(System *cpu) {
    int result_binary[8];
    int overflow = 0;
    char hex1[3], hex2[3];
    
    switch (cpu->instructionReg) {
        // Arithmetic operations
        case OP_ADD_B:
            printf("EXECUTE: ADD B (A + B -> A)\n");
            snprintf(hex1, sizeof(hex1), "%02X", cpu->A);
            snprintf(hex2, sizeof(hex2), "%02X", cpu->B);
            if (ALU_execute(OP_ADD, hex1, hex2, result_binary, &overflow)) {
                uint8_t result = 0;
                for (int i = 0; i < 8; i++) result |= result_binary[i] << (7 - i);
                cpu->A = result;
                update_flags(cpu, cpu->A, overflow);
            }
            cpu->programCounter++;
            break;
            
        case OP_ADD_C:
            printf("EXECUTE: ADD C (A + C -> A)\n");
            snprintf(hex1, sizeof(hex1), "%02X", cpu->A);
            snprintf(hex2, sizeof(hex2), "%02X", cpu->C);
            if (ALU_execute(OP_ADD, hex1, hex2, result_binary, &overflow)) {
                uint8_t result = 0;
                for (int i = 0; i < 8; i++) result |= result_binary[i] << (7 - i);
                cpu->A = result;
                update_flags(cpu, cpu->A, overflow);
            }
            cpu->programCounter++;
            break;
            
        case OP_SUB_B:
            printf("EXECUTE: SUB B (A - B -> A)\n");
            snprintf(hex1, sizeof(hex1), "%02X", cpu->A);
            snprintf(hex2, sizeof(hex2), "%02X", cpu->B);
            if (ALU_execute(OP_SUB, hex1, hex2, result_binary, &overflow)) {
                uint8_t result = 0;
                for (int i = 0; i < 8; i++) result |= result_binary[i] << (7 - i);
                cpu->A = result;
                update_flags(cpu, cpu->A, overflow);
            }
            cpu->programCounter++;
            break;

        case OP_SUB_C:
            printf("EXECUTE: SUB C (A - C -> A)\n");
            snprintf(hex1, sizeof(hex1), "%02X", cpu->A);
            snprintf(hex2, sizeof(hex2), "%02X", cpu->C);
            if (ALU_execute(OP_SUB, hex1, hex2, result_binary, &overflow)) {
                uint8_t result = 0;
                for (int i = 0; i < 8; i++) result |= result_binary[i] << (7 - i);
                cpu->A = result;
                update_flags(cpu, cpu->A, overflow);
            }
            cpu->programCounter++;
            break;
        
        // Stack operations
        case OP_PUSH_A:
            printf("EXECUTE: PUSH A\n");
            push_stack(cpu, cpu->A);
            cpu->programCounter++;
            break;
            
        case OP_PUSH_B:
            printf("EXECUTE: PUSH B\n");
            push_stack(cpu, cpu->B);
            cpu->programCounter++;
            break;
            
        case OP_POP_A:
            printf("EXECUTE: POP A\n");
            cpu->A = pop_stack(cpu);
            cpu->programCounter++;
            break;
            
        case OP_POP_B:
            printf("EXECUTE: POP B\n");
            cpu->B = pop_stack(cpu);
            cpu->programCounter++;
            break;
            
        // Control flow
        case OP_JMP:
            printf("EXECUTE: JMP\n");
            if (cpu->programCounter + 2 < 0x3FFF) {
                uint16_t jump_addr = (cpu->memory[cpu->programCounter + 2] << 8) | 
                                    cpu->memory[cpu->programCounter + 1];
                cpu->programCounter = jump_addr & 0x3FFF;
                printf("Jumping to address: 0x%04X\n", cpu->programCounter);
            } else {
                cpu->programCounter += 3;
            }
            break;
            
        case OP_HLT:
            printf("EXECUTE: HLT (Halt)\n");
            break;
            
        default:
            printf("EXECUTE: Unknown opcode 0x%02X\n", cpu->instructionReg);
            cpu->programCounter++;
            break;
    }
    cpu->programCounter &= 0x3FFF; // Ensure 14-bit masking
}
void update_flags(System *cpu, uint8_t result, bool carry) {
    // Sign flag (MSB set)
    cpu->flags.S = (result & 0x80) != 0;
    
    // Zero flag (result is zero)
    cpu->flags.Z = (result == 0);
    
    // Parity flag (even parity)
    uint8_t parity = result;
    parity ^= parity >> 4;
    parity ^= parity >> 2;
    parity ^= parity >> 1;
    cpu->flags.P = (parity & 1) == 0;
    
    // Carry flag
    cpu->flags.CY = carry;
    
    printf("Flags updated: S=%d, Z=%d, P=%d, CY=%d\n",
           cpu->flags.S, cpu->flags.Z, cpu->flags.P, cpu->flags.CY);
}

void push_stack(System *cpu, uint8_t value) {
    if (cpu->stackPointer > 0) {
        cpu->stackPointer--;
        cpu->memory[cpu->stackPointer] = value;
        printf("PUSH: Value 0x%02X pushed to SP=0x%04X\n", value, cpu->stackPointer);
    } else {
        printf("STACK OVERFLOW!\n");
    }
}

uint8_t pop_stack(System *cpu) {
    if (cpu->stackPointer < 0x3FFF) {
        uint8_t value = cpu->memory[cpu->stackPointer];
        cpu->stackPointer++;
        printf("POP: Value 0x%02X popped from SP=0x%04X\n", value, cpu->stackPointer);
        return value;
    } else {
        printf("STACK UNDERFLOW!\n");
        return 0;
    }
}

void display_registers(System *cpu) {
    printf("\n=== CPU REGISTERS ===\n");
    printf("A: 0x%02X  B: 0x%02X  C: 0x%02X\n", cpu->A, cpu->B, cpu->C);
    printf("D: 0x%02X  E: 0x%02X  H: 0x%02X  L: 0x%02X\n", cpu->D, cpu->E, cpu->H, cpu->L);
    printf("Flags: S=%d Z=%d P=%d CY=%d\n", cpu->flags.S, cpu->flags.Z, cpu->flags.P, cpu->flags.CY);
    printf("PC: 0x%04X  SP: 0x%04X  IR: 0x%02X\n", cpu->programCounter, cpu->stackPointer, cpu->instructionReg);
    printf("=====================\n\n");
}

void display_memory(System *cpu, uint16_t address, int count) {
    printf("Memory at 0x%04X: ", address);
    for (int i = 0; i < count && address + i < 16384; i++) {
        printf("%02X ", cpu->memory[address + i]);
    }
    printf("\n");
}

char* get_opcode_name(uint8_t opcode) {
    switch (opcode) {
        case OP_ADD_B:  return "ADD B";
        case OP_ADD_C:  return "ADD C";
        case OP_SUB_B:  return "SUB B";
        case OP_SUB_C:  return "SUB C";
        case OP_PUSH_A: return "PUSH A";
        case OP_PUSH_B: return "PUSH B";
        case OP_POP_A:  return "POP A";
        case OP_POP_B:  return "POP B";
        case OP_JMP:    return "JMP";
        case OP_HLT:    return "HLT";
        default:        return "UNKNOWN";
    }
}

int main() {
    System cpu;
    initialize_system(&cpu);
    
    // Initialize some registers for testing
    cpu.A = 0x7F;
    cpu.B = 0x01;
    cpu.C = 0x0F;
	// simple A=A+B
	// cpu.memory[0x0000]=OP_ADD_B;
	// cpu.memory[0x0001]=OP_HLT
	
    //Arethematic 
    // Load a simple program into memory
    // Program: ADD B, PUSH B, ADD C, HLT
    //cpu.memory[0x0000] = OP_ADD_B; 
    //cpu.memory[0x0001] = OP_PUSH_A;
    //cpu.memory[0x0002] = OP_ADD_C;
    //cpu.memory[0x0003] = OP_HLT;
    
    // Program: SUB B, PUSH A, SUB C, HLT A=(A-B)-C
    cpu.memory[0x0000] = OP_SUB_B;   // A = A - B
    cpu.memory[0x0001] = OP_PUSH_A;   // Push result to stack
    cpu.memory[0x0002] = OP_SUB_C;   // A = A - C  
    cpu.memory[0x0003] = OP_HLT;

    printf("=== 8-BIT CPU SIMULATION ===\n");
    printf("Initial state:\n");
    display_registers(&cpu);
    
    // Execution loop
    int step = 0;
    while (cpu.instructionReg != OP_HLT && step < 10) {
        printf("\n--- Step %d ---\n", ++step);
        
        fetch_instruction(&cpu);
        execute_instruction(&cpu);
        display_registers(&cpu);
        display_memory(&cpu, cpu.stackPointer, 4);
        
        // Small delay for readability
        for (volatile int i = 0; i < 1000000; i++);
    }
    
    printf("Execution completed.\n");
    return 0;
}
