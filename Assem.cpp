/*
 * Assembler main program that runs the assembler and emulator.
 */
#include "stdafx.h"    
#include <stdio.h>

#include "Assembler.h"

int main(int argc, char* argv[])
{
    Assembler assem(argc, argv);

    // Establish the location of the labels.
    assem.PassI();

    // Display the symbol table.
    assem.DisplaySymbolTable();

    // Finish the translation and output it to the screen.
    assem.PassII();

    // Run the emulator on the translation of the assembler language program that was generated in Pass II.
    assem.RunProgramInEmulator();

    // Run was successful.
    return 0;
}
