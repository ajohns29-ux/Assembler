//
// Class to parse and provide information about instructions. 
//
#pragma once

#include "SymTab.h"

// The elements of an instruction.
class Instruction
{
public:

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

    string FindContents(SymbolTable & a_symtabl);

    inline bool HasContents()
    {
        return !m_OpCode.empty() && m_OpCode != "ds" && m_OpCode != "org" && m_OpCode != "end";
    }

    // To access the label
    inline string& GetLabel() {

        return m_Label;
    };

    // To determine if a label is blank.
    inline bool IsLabel() {

        return !m_Label.empty();
    };

private:

    // The elemements of a instruction
    string m_Label;        // The label.
    string m_OpCode;       // The symbolic op code.
    string m_Operand1;     // The first operand. 
    string m_Operand2;     // The second operand. 

    string m_instruction;  // The original instruction.

    // Derived values.
    int m_NumOpCode;       // The numerical value of the op code for machine language equivalents.
    InstructionType m_type; // The type of instruction.

    bool m_IsNumericOperand1; // == true if the operand1 is numeric.  Operand 2 should never be numeric.
    int m_Operand1Value;   // The value of the operand1 if it is numeric.

    string RemoveComment(const string& a_line);
    bool ParseLine(string a_line, string& a_label, string& a_opcode, string& a_operand1, string& a_operand2);

    struct OpInfo
    {
        int code;
        int operands;
    };
};
