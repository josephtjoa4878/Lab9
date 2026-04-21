/*
 ============================================================================
 Name        : main.c
 Author      : Austin Tian
 Revised by  : Joseph Alexander Tjoa
 Version     : Lab 8
 Copyright   : Copyright 2023
 Description : main code in C for MIPS Simulator
 ============================================================================
 */
#include "header.h"

int main (int argc, char *argv[]) {
    char *mem = NULL;  // memory space pointer.
    FILE *fp = NULL;
    int stopChar;

    // Step 1: Parse the ASM code
    // Check if the user provided the MIPS.asm file as an argument
    if (argc < 2) {
        puts("\nIncorrect number of arguments.");
        puts("Usage: ProgramName.exe MIPSCode.asm \n");
        stopChar = getchar();
        return EXIT_FAILURE;
    }

    // Open the assembly file for reading
    if ((fp = fopen(argv[1], "r")) == NULL) {
        printf("Input file could not be opened.");
        stopChar = getchar();
        return EXIT_FAILURE;
    }

    // Call the parser to fill Data_storage and Instruction_storage
    parse_MIPS(fp);
    fclose(fp); // Close the file after parsing is complete

    // Step 2: Setup the memory
    // Initialize 1MB of memory with zeros
    mem = init_memory();
    printf("Memory initialized at base address: %p\n", (void*)mem);

    // Step 3: Load the code into memory (Lab 7 requirement)
    puts("----Lab 7 Code Starts to Parse the ASM Code----");
    loadCodeToMem(mem);

    // Step 4 & 5: CPU Fetch and Decode (Lab 8 requirement) [cite: 2, 31]
    puts("----Lab 8 Code Starts to Fetch and Decode the Code----");
    // This calls the logic in lab8_9.c to start the fetch/decode loop
    CPU(mem);

    // Step 6: Cleanup
    // Free the allocated 1MB memory to prevent leaks
    free_memory(mem);

    puts("\nLab 8 Execution Complete. Press any key to exit.");
    stopChar = getchar();

    return EXIT_SUCCESS;
}
