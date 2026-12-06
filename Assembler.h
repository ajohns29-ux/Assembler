//
//		Assembler class.  This is a container for all the components that make up the assembler. 
//      This class runs an assembler, accesses it's symbol table, and use it's emulator.
//		

#pragma once 

#include "SymTab.h"
#include "Instruction.h"
#include "FileAccess.h"
#include "Emulator.h"

class Assembler
{

    public:

        // constructor for the class.
        Assembler(int argc, char* argv[]);
        ~Assembler();
    
        // Pass I - establish the locations of the symbols.
        void PassI();
    
        // Pass II - generate a translation.
        void PassII();
    
        // Display the symbols in the symbol table.
        void DisplaySymbolTable();
    
        // Run emulator on the translation.
        void RunProgramInEmulator();
    
    private:

        // Assmbler has its own file acess object, symbol table object, instruction object, and emulator object.
        FileAccess m_facc;	    
        SymbolTable m_symtab;   
        Instruction m_inst;	   
        Emulator m_emul;       
};
