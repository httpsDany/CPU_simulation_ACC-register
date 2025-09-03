
---

# 🖥️ ACC-Based 8-Bit CPU Emulator

## 📌 Overview

This project is a **software simulation of an 8-bit accumulator (ACC) CPU**.
It emulates the essential hardware components of a classic microprocessor — registers, program counter, instruction register, stack, ALU, and flags — while allowing step-by-step execution of instructions stored in memory.

Unlike a general-purpose 8-bit CPU (like Intel 8080/Z80), this emulator is **ACC-centric**:
So there is only one register 'A' where all the ALU operation goes through

* All arithmetic and logic operations go through the **Accumulator (A register)**.
* Other registers (B, C, D, E, H, L) act as **sources or temporary storage**, but not as independent operands for ALU operations.

---

## ⚡ Key Features

* **8-bit register set:** `A (ACC), B, C, D, E, H, L`.
* **Program Counter (PC):** Tracks current instruction address in memory.
* **Instruction Register (IR):** Holds the current opcode being executed.
* **Stack Pointer (SP):** Manages stack operations (default top of memory at `0x3FFF`).
* **ALU (Arithmetic Logic Unit):** Executes ADD, SUB, and other arithmetic/logic operations.
* **Flag Register:** Updates after ALU ops:

  * **S (Sign Flag)** → 1 if MSB of result = 1 (negative).
  * **Z (Zero Flag)** → 1 if result = 0.
  * **P (Parity Flag)** → 1 if result has even number of 1 bits.
  * **CY (Carry Flag)** → 1 if carry/borrow occurs in unsigned arithmetic.

---

## 🔄 Simulation Workflow

### 1. **Fetch Cycle**

* PC points to an address in memory.
* Instruction at `Memory[PC]` is loaded into IR.
* PC increments to next instruction.

**Data flow:**

```
PC → Memory → IR
```

### 2. **Decode Cycle**

* IR’s opcode is passed to the **Decoder (control logic)**.
* Control logic determines which operation to execute.

**Data flow:**

```
IR → Decoder → Control Signals
```

### 3. **Execute Cycle**

* ALU performs the required operation.
* Operands are typically `ACC + Register` or `ACC - Register`.
* Result is stored back in ACC.
* Flags are updated accordingly.

**Data flow (example: ADD B):**

```
ACC + B → ALU → ACC
Flags → Updated
```

### 4. **Stack Operations**

* `PUSH reg`: SP decremented, register value stored at `[SP]`.
* `POP reg`: Value loaded from `[SP]`, SP incremented.

**Data flow (example: PUSH B):**

```
B → Memory[SP]
SP → SP - 1
```

---

## 🆚 Difference from Normal 8-bit CPUs

| Feature                   | ACC CPU Emulator                             | Normal 8-bit CPU (e.g., 8080/Z80)                           |
| ------------------------- | -------------------------------------------- | ----------------------------------------------------------- |
| **Arithmetic Operations** | Always through **Accumulator (A)**           | Many CPUs support register-to-register or memory arithmetic |
| **Instruction Set**       | Minimal (ADD, SUB, PUSH, POP, HLT, etc.)     | Richer instruction sets (MOV, CMP, INC, DAA, etc.)          |
| **Flags**                 | Simplified: S, Z, P, CY                      | Full set (S, Z, P, CY, AC, sometimes OV)                    |
| **Memory Map**            | Fixed small RAM (0x0000 – 0x3FFF)            | Larger memory space, often segmented                        |
| **Control Logic**         | Implicit in emulator code (Decoder function) | Hardwired or microprogrammed in silicon                     |
| **Stack Handling**        | Simple push/pop at top of memory (0x3FFF)    | Dedicated stack instructions, more flexible                 |
| **Execution**             | Step-by-step, verbose logging                | Hardware parallelism, no verbose logs                       |

---

## 🧪 Example Run

```
Initial state:
A=0x7F, B=0x01, C=0x0F, PC=0x0000, SP=0x3FFF

Step 1: FETCH → PC=0x0000, IR=0x10 (ADD B)
         EXECUTE: A = A + B = 0x7F + 0x01 = 0x80
         Flags updated: S=1, Z=0, P=0, CY=0

Step 2: FETCH → PC=0x0001, IR=0x1A (PUSH B)
         EXECUTE: SP=0x3FFE, Memory[SP]=0x01
```

---

## 🛠️ How It Works Internally

* **Memory (`0x0000–0x3FFF`)** stores both instructions and data.
* **PC & IR** work together to fetch and decode instructions.
* **ALU** executes only via the **Accumulator**.
* **Flags** get updated on each ALU operation.
* **Control Logic (Decoder)** is implemented in code as an `if/else` or `switch` over opcodes.
* **Stack** grows downward in memory (from `0x3FFF`).

---

## 📚 Learning Value

This emulator provides a clear **hands-on understanding of how CPUs work at the micro-operation level**:

* Instruction fetch/decode/execute cycle.
* Role of registers, memory, and stack.
* Flag behavior in arithmetic operations.
* Difference between **hardware microprocessors** and **software simulations**.

