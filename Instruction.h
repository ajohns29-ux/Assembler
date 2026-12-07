//
// Class to parse and provide information about instructions. This class includes all of the parts of an instruction.
//

#pragma once

#include "SymTab.h"

class Instruction
{
    public:

        // constructor and deconstructor.
        Instruction();
        ~Instruction();

        // Codes to indicate the type of instruction we are processing.
        enum InstructionType {
            ST_MachineLanguage, 	// A machine language instruction.
            ST_AssemblerInstr,      // Assembler Language instruction.
            ST_Comment,             // Comment or blank line
            ST_End                  // end instruction.
        };

        // Parse the Instruction.
        InstructionType ParseInstruction(string a_line);

        // Get location of the next instruction
        int LocationNextInstruction(int a_loc);

        // Find the contents of a instruction.
	    string FindContents(SymbolTable &a_symtab);

        // determines if instruction has contents inside.
        inline bool HasContents()
        {
            return !m_OpCode.empty() && m_OpCode != "ds" && m_OpCode != "org" && m_OpCode != "end";
        }

        // To access the label
        inline string &GetLabel() 
        {
            return m_Label;
        };

        // To determine if a label is blank.
        inline bool IsLabel() 
        {

            return !m_Label.empty();
        };

    private:

        // The elemements of a instruction
        string m_Label;        // The label.
        string m_OpCode;       // The symbolic op code.
        string m_Operand1;     // The first operand. 
        string m_Operand2;     // The second operand. 

        // The numerical value of the op code for machine language equivalents.
        int m_NumOpCode;       

        // == true if the operand1 is numeric. 
        bool m_IsNumericOperand1;

        // The value of the operand1 if it is numeric.
        int m_Operand1Value;   

        // remove comments of an instruction.
        string RemoveComment(const string &a_line);

        // parse the line of the instruction into its elements.
        bool ParseLine(string a_line, string &a_label, string &a_opcode, string &a_operand1, string &a_operand2);

        // struct that stores the code/numeric opcode number and the number of operands that opcode expects.
        struct OpInfo
        {
            int code;
            int operands;
        };
};
