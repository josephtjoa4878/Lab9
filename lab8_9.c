/*
 * To change this license header, choose License Headers in Project Properties.
 * To change this template file, choose Tools | Templates
 * and open the template in the editor.
 */
// Please finish the following functions for lab 8.
// Lab 8 will perform the following functions:
//   1. Fetch the code stored in memory
//   2. Decode the code and prepare for the execution of the code.
//   3. Setup the execution function for CPU.

// Lab 9 will perform the following functions:
//   4. Execute the code stored in the memory and print the results.
#include "header.h"
#include "lab8header.h"
extern char *regNameTab[N_REG];
unsigned int PCRegister = 0; // PC register, always pointing to the next instruction.

void CPU(char *mem){
    unsigned int machineCode = 0;
    unsigned char opcode = 0;

    // Start execution at the beginning of the code section
    PCRegister = CODESECTION;

    do {
        printf("\nPC: 0x%04x\n", PCRegister);

        //  Fetch the 32-bit instruction from memory
        machineCode = CPU_fetchCode(mem, PCRegister);

        // MIPS.asm ends with machine code 0 (or syscall/END logic)
        if (machineCode == 0)
            break;

        //  Update PC to point to the next instruction (4 bytes away)
        PCRegister += 4;

        //Decode the instruction to find the Opcode or Function code
        opcode = CPU_Decode(machineCode);
        printf("Decoded Opcode/Funct is: %02X\n", opcode);

		CPU_Execution(opcode,machineCode,mem);


    } while (1);

    //Display results as required
    printRegisterFiles();
    printDataMemoryDump(mem);
}

// Lab 8 - Step 1. Finish the CPU_fectchCode function to
//         read the code section from memory and
//         get the 32-bit machine code from the memory.
unsigned int CPU_fetchCode(char *mem, int codeOffset){
    unsigned int machineCode = 0;

    // We pull 4 bytes and shift them into a single 32-bit unsigned integer.
    // Using bitwise OR (|) to combine them.
    machineCode = (unsigned char)mem[codeOffset] |
                  (unsigned char)mem[codeOffset + 1] << 8 |
                  (unsigned char)mem[codeOffset + 2] << 16 |
                  (unsigned char)mem[codeOffset + 3] << 24;

    return machineCode;
}
// Lab 8 - Step 2. Finish the CPU_Decode function to
//         decode the instruction and return the
//         opcode/function of the instruction.
//         Hints: Need to consider how to find the opcode/function from different types of instructions:
//                i.e., I-, J- and R-type instructions.
//                The return value should be a 6-bit bianry code.
unsigned char CPU_Decode(unsigned int machineCode){
    // Opcode is always the most significant 6 bits [cite: 22]
    unsigned char opcode = (machineCode >> 26) & 0x3F;

    // R-type instructions have an opcode of 0.
    // If so, the operation is defined by the 'function' field (last 6 bits).
    if (opcode == 0){
        return (unsigned char)(machineCode & 0x3F);
    }

    return opcode;
}
// Lab 9: Finish the function CPU_Execution to run all the instructions.
void CPU_Execution(unsigned char opcode, unsigned int machineCode, char *mem){
    unsigned char rs = 0, rt = 0, rd = 0;
    short immediate = 0; // signed 16-bit for sign extension
    int address = 0;

    switch (opcode)  // execute different functions when opcode is set differently.
    {
		// This is an example how lab will be executed. Please follow this example and finish exections of the code.
		// Hint: you need to implement the following instructions here:
		//       la, add, lb, bge, lw, sw, addi, j
		// la (opcode 0b101111 = 0x2F)
		// I-type: load address (immediate) into rt
        case 0b101111:   //"la" instruction.
            // assign the address rt = immediate address stored in machineCode;
            // first find the rt index in the register array.
            rt = (machineCode >> 16) & 0x1F;
            regFile[rt] = (machineCode & 0x0000FFFF);

            // zero-extended address

            if (DEBUG_CODE){
                printf("la: %s = 0x%08X\n", regNameTab[rt], regFile[rt]);
                printf("****** PC Register is 0x%08X ******\n", PCRegister);
            }

            break;

            // lb (opcode 0x20)
            // I-type: load byte (sign-extended) from memory
            // rt = MEM[ rs + sign_ext(immediate)]

        case 0x20:
            if (((machineCode >> 26) & 0x3F) == 0x00) {
                // R-type: add — rd = rs + rt
                rs = (machineCode >> 21) & 0x1F;
                rt = (machineCode >> 16) & 0x1F;
                rd = (machineCode >> 11) & 0x1F;
                regFile[rd] = regFile[rs] + regFile[rt];
                if (DEBUG_CODE){
                    printf("add: %s = %s + %s = 0x%08X\n",
                           regNameTab[rd], regNameTab[rs], regNameTab[rt], regFile[rd]);
                    printf("****** PC Register is 0x%08X ******\n", PCRegister);
                }
            } else {
                // I-type: lb — rt = sign_ext( MEM[rs + imm] )
                rs = (machineCode >> 21) & 0x1F;
                rt = (machineCode >> 16) & 0x1F;
                immediate = (short)(machineCode & 0x0000FFFF);  // sign-extend
                {
                    int effectiveAddr = regFile[rs] + (int)immediate;
                    regFile[rt] = (signed char)read_byte(mem, effectiveAddr);
                }
                if (DEBUG_CODE){
                    printf("lb: %s = 0x%08X (from mem[0x%08X])\n",
                           regNameTab[rt], regFile[rt], regFile[rs] + (int)immediate);
                    printf("****** PC Register is 0x%08X ******\n", PCRegister);
                }
            }
            break;


			// lw (opcode 0x23)
			// I-type : load word from memory
			// rt = MEM [ rs + sign_ext (immediate)

        case 0x23:
            rs = (machineCode >> 21) & 0x1F;
            rt = (machineCode >> 16) & 0x1F;
            immediate = (short) (machineCode & 0x0000FFFF);
            {
                int effectiveAddr = regFile[rs] + (int)immediate;
                regFile[rt] = (int)read_dword(mem, effectiveAddr);

            }
            if (DEBUG_CODE){
                printf("lw: %s = 0x%08X (from mem[0x%08X])\n", regNameTab[rt],regFile[rt], regFile[rs] + (int)immediate);
                printf("****** PC Register is 0x%08X ******\n", PCRegister);
            }
            break;

            // sw (opcode 0x2B)
            // I-type: store word to memory
            // MEM[rs +sign_ext(immediate) ] = rt

        case 0x2B:
            rs =( machineCode >> 21) & 0x1F;
            rt = (machineCode >> 16) & 0x1F;
            immediate = (short)(machineCode & 0x0000FFFF);
            {
                int effectiveAddr = regFile[rs] + (int)immediate;
                write_dword(mem, effectiveAddr, (unsigned int)regFile[rt]);

            }
            if (DEBUG_CODE){
               printf("sw: MEM[0x%08X] = %s (0x%08X)\n",
                       regFile[rs] + (int)immediate, regNameTab[rt], regFile[rt]);
                printf("****** PC Register is 0x%08X ******\n", PCRegister);
            }
            break;

            //addi (opcode 0x08)
            // I-type: rt = rs + sign_ext(immediate)

             case 0x08:
            rs = (machineCode >> 21) & 0x1F;
            rt = (machineCode >> 16) & 0x1F;
            immediate = (short)(machineCode & 0x0000FFFF);
            regFile[rt] = regFile[rs] + (int)immediate;
            if (DEBUG_CODE){
                printf("addi: %s = %s + %d = 0x%08X\n",
                       regNameTab[rt], regNameTab[rs], (int)immediate, regFile[rt]);
                printf("****** PC Register is 0x%08X ******\n", PCRegister);
            }
            break;

            //bge (opcode 0x01)
            // I-type : if rs >= rt , branch to (address * 4) in code section
            // PCRegister is already advance by 4 before this call
            // The stored address field is the instruction index of the target.

            case 0x01:
            rs = (machineCode >> 21) & 0x1F;
            rt = (machineCode >> 16) & 0x1F;
            address = (int)(machineCode & 0x0000FFFF);  // target instruction index
            if (regFile[rs] >= regFile[rt]){
                // Branch: jump to the target address (stored as instruction index)
                PCRegister = CODESECTION + address * WORD_SIZE;
                if (DEBUG_CODE){
                    printf("bge: BRANCH TAKEN -> PC = 0x%08X\n", PCRegister);
                }
            } else {
                if (DEBUG_CODE){
                    printf("bge: branch NOT taken (%s=%d < %s=%d)\n",
                           regNameTab[rs], regFile[rs], regNameTab[rt], regFile[rt]);
                    printf("****** PC Register is 0x%08X ******\n", PCRegister);
                }
            }
            break;



            // j (opcode 0x02)
            // J-type: jump to target address(insturction index)

              case 0x02:
            address = (int)(machineCode & 0x03FFFFFF);  // 26-bit target
            PCRegister = CODESECTION + address * WORD_SIZE;
            if (DEBUG_CODE){
                printf("j: JUMP -> PC = 0x%08X\n", PCRegister);
            }
            break;



        // Should never go to default part when complete. Otherwise, that is a mistake.
        default:
            printf("Wrong instruction! You need to fix this instruction %02X %08X\n", opcode,  machineCode);
            system("PAUSE");
            exit(3);  // exit the program if running here.
            break;
    }
}
// Lab 8 - Step 3. Print all the 32 registers in regFile and names saved in
//         regNameTab. For example, it should print
//         $zero = 0x00000000
//         $at  = ... ... etc.
void printRegisterFiles(){
    printf("\n--- MIPS Register File Contents ---\n");
    for (int i = 0; i < 32; i++){
        // Display register name and its hex value
        printf("%-6s = 0x%08X", regNameTab[i], regFile[i]);

        // Formatting: 4 registers per row for readability
        if ((i + 1) % 4 == 0) printf("\n");
        else printf("\t");
    }
}

 // Lab 8 - Step 4. Call function memory_dump and pass the proper parameters to dump the first 256
//          bytes from Data section.
void printDataMemoryDump(char *mem){
    printf("\n--- Memory Dump: Data Section (256 Bytes) ---\n");
    // DATASECTION is defined as 0x2000 in header.h
    memory_dump(mem, DATASECTION, 256);
}
