#include "stdafx.h"
#include "Instruction.h"
#include "Errors.h"
#include <sstream>
#include <string>
#include <algorithm>


/**/
/*

NAME

	Instruction::Instruction()

SYNOPSIS

	Instruction::Instruction()

DESCRIPTION

	This function is a constructor to initialize the variables of the instruction object.

RETURNS

	No return value.

*/
/**/
Instruction::Instruction()
{
	// default value for instruction variables.
	m_NumOpCode = 0;
	m_IsNumericOperand1 = false;
	m_Operand1Value = 0;
}
/* Instruction::Instruction() */




/**/
/*

NAME

	Instruction::~Instructor()

SYNOPSIS

	Instruction::~Instruction()

DESCRIPTION

	This function is a deconstructor for the instruction class.

RETURNS

	No return value.

*/
/**/
Instruction::~Instruction()
{

}
/* Instruction::~Instruction() */





/**/
/*

NAME

	Instruction::ParseInstruction()

SYNOPSIS

	Instruction::InstructionType Instruction::ParseInstruction(string a_line)

	a_line -> the current line to be parsed.

DESCRIPTION

	This function determines the instruction type of an instruction by parsing it into its parts. Instructions are also checked for errors in formatting. 

RETURNS

	Returns the type of instruction the current line is. This means a comment, end, machine language, or assembly instruction.

*/
/**/
Instruction::InstructionType Instruction::ParseInstruction(string a_line)
{
	// remove comments from instruction.
	string line = RemoveComment(a_line);

	// Break line into lable, opt code, and up two operands.
	if (!ParseLine(line, m_Label, m_OpCode, m_Operand1, m_Operand2))
	{
		Errors::RecordError("Extra statement elements.");
	}

	// allow opcode case non sensitivity.
	for (char &c : m_OpCode)
	{
		c = tolower(static_cast<unsigned char>(c));
	}

	// initialize variables for operand1 and opcode.
	m_NumOpCode = 0;
	m_Operand1Value = 0;
	m_IsNumericOperand1 = false;

	// if current label does not begin with a alphabetic character and is not empty, record an error.
	if (!m_Label.empty() && !isalpha(static_cast<unsigned char>(m_Label[0])))
	{
		Errors::RecordError(m_Label + " is not a valid label and must begin with a letter.");
	}

	// if current opcode is empty, then return the current instruction into comment to make assembler continue.
	if (m_OpCode.empty())
	{
		// if there a label, record error for missing op code.
		if (!m_Label.empty())
		{
			Errors::RecordError("Op Code not found.");
		}
		
		return Instruction::ST_Comment;
	}

	// if the opcode has end, the instuction is the end instruction.
	if (m_OpCode == "end")
	{
		return Instruction::ST_End;
	}

	// if the opcode is ds, org, dc, identify potential errors before returning the current instruction as an assembler instruction. 
	if (m_OpCode == "ds" || m_OpCode == "org" || m_OpCode == "dc")
	{
		// declare status variable to determine if operand1 is in the correct format.
		int status = 0;

		// if there is no operand1, record an error and change status to 1 to indicate the current instruction has an invalid operand.
		if (m_Operand1.empty())
		{
			Errors::RecordError("Missing operand for " + m_OpCode);
			status = 1;
		}
		else
		{
			// operand1 has a value, check whether it has non digit characters and change status to 1 to indicate non-numeric characters.
			for (char c : m_Operand1)
			{	
				if (!isdigit(static_cast<unsigned char>(c)))
				{
					status = 1;
				}
			}

			// if status is 0, operand1 is in correct format, remove leading zeros.
			if(status == 0)
			{
				// variable to hold the position of the first zero.
				size_t firstOpPos = m_Operand1.find_first_not_of('0');

				// variable to hold operand after removing zeros.
				string trimmed = "";

				// if operand only contains zeros, trimmed string is equal to just one zero, otherwise trim the string at the position where the zeros begin.
				if (firstOpPos == string::npos)
				{
					trimmed = "0";
				}
				else
				{
					trimmed = m_Operand1.substr(firstOpPos);
				}

				// if the string after trim has more than 5 characters, set status equal to 2 to indicate operand1 is too large, otherwise turn numbered string into an integer.
				if (trimmed.size() > 5)
				{
					status = 2;
				}
				else
				{
					m_Operand1Value = stoi(trimmed);
				}
				
			}

			// if status equals 1, operand1 had non numeric data, record an error.
			if (status == 1)
			{
				Errors::RecordError("Operand of " + m_OpCode + " must be a number.");
			}
			else
			{
				// if status equals 2, operand1 was too large, record an error.
				if (status == 2)
				{
					Errors::RecordError("Operand of " + m_OpCode + " is too large.");
				}
			}

		}

		// if operand2 is not empty, there is extra operands, record an error.
		if (!m_Operand2.empty())
		{
   	 		Errors::RecordError("Extra operands for " + m_OpCode);
		}

		// if status equals 0, then operand1 was in the correct format and is numeric.
		m_IsNumericOperand1 = (status == 0);

		// storage, constants, or origin calls are assembler instructions.
		return ST_AssemblerInstr;
	}

	// passed here, instruction must be machine language, find numeric opcode with map.
	static const map<string, OpInfo> machineOpCodes = { {"add", {1,2}}, {"sub", {2,2}}, {"mult", {3,2}}, {"div", {4,2}}, {"copy", {5,2}},
		{"read", {7,1}}, {"write", {8,1}}, {"b", {9,1}}, {"bm", {10,2}}, {"bz", {11,2}}, {"bp", {12,2}}, {"halt", {13,0}} };

	// if opcode of current instruction is not in the map, record an error and return instruction as machine language.
	auto p = machineOpCodes.find(m_OpCode);
	if (p == machineOpCodes.end())
	{
		Errors::RecordError("Illegal operation code " + m_OpCode);
		return ST_MachineLanguage;
	}

	// set the numeric opcode using the map and declare a count variable to determine whether there are 2 operands.
	m_NumOpCode = p->second.code;

	int count = (!m_Operand1.empty()) + (!m_Operand2.empty());

	// if there are less operands in the instruction than the op code allows for, record an error.
	if (count < p->second.operands)
	{
		Errors::RecordError("Missing operands.");
	}
	
	// if there are more operands in the instruction than the op code allows for, record an error.
	if (count > p->second.operands)
	{
		Errors::RecordError("Extra operands.");
	}

	// if operand1 is empty and its first character is not alphabetic, print an error.
	if (!m_Operand1.empty() && !isalpha(static_cast<unsigned char>(m_Operand1[0])))
	{
		Errors::RecordError("Operand 1 must be symbolic.");
	}

	// if operand2 is empty and its first character is not alphabetic, print an error.
	if (!m_Operand2.empty() && !isalpha(static_cast<unsigned char>(m_Operand2[0])))
	{
		Errors::RecordError("Operand 2 must be symbolic.");
	}

	// instruction is not comment, end, or assembler, so return machine language 
	return ST_MachineLanguage;

}
/* Instruction::InstructionType Instruction::ParseInstruction(string a_line) */





/**/
/*

NAME

	Instruction::RemoveComment()

SYNOPSIS

	string Instruction::RemoveComment(const string &a_line)

	a_line -> current instruction that may have a comment.

DESCRIPTION

	This function removes the comments from the current instruction by finding the semicolon and removing everything after it.

RETURNS

	Returns a string of the same instruction without the comment.

*/
/**/
string Instruction::RemoveComment(const string &a_line)
{
	// find the position of the semicolon.
	size_t pos = a_line.find(';');

	// if no position was found, line had no comment so return the line as normal.
	if (pos == string::npos)
	{
		return a_line;
	}

	// otherwise, removed everything beyond the comment and return it.
	string temp = a_line;
	return temp.erase(pos);
}
/* string Instruction::RemoveComment(const string &a_line) */





/**/
/*

NAME

	Instruction::ParseLine()

SYNOPSIS

	bool Instruction::ParseLine(string a_line, string &a_label, string &a_opcode, string &a_operand1, string &a_operand2)

	a_line -> current line of instruction.
	a_label -> variable to store the label of the instruction.
	a_opcode -> variable to store the opcode of the instruction.
	a_operand1 -> variable to store the first operand of the instruction.
	a_operand2 -> variable to store the seconds operand of the instruction.

DESCRIPTION

	This function parses a line into label, opcode, and operands using istringstream.

RETURNS

	Returns true if the second operand was the end of the instruction and returns false if the second operand was not at the end of the instruction. In other words, the function returns if the current instruction is in the correct format.

*/
/**/
bool Instruction::ParseLine(string a_line, string &a_label, string &a_opcode, string &a_operand1, string &a_operand2)
{
	// Replace commas with blanks. 
	replace(a_line.begin(), a_line.end(), ',', ' ');

	// create istring stream object with line and declare string arguments.
	istringstream ins(a_line);
	a_label = a_opcode = a_operand1 = a_operand2 = "";

	// if there is no instruction, nothing to parse.
	if (a_line.empty()) return true;

	// create string to take in any extra characters after operand2.
	string extra = "";

	// if first character is not a space or a tab, there is a label. 
	if (a_line[0] != ' ' && a_line[0] != '\t')
	{
		ins >> a_label;
	}

	// using istringstream object, retrieve the label, opcode, and operands
	ins >> a_opcode >> a_operand1 >> a_operand2 >> extra;

	// return whether or not any extra characters were present after operand2
	return extra == "";
}
/* bool Instruction::ParseLine(string a_line, string &a_label, string& a_opcode, string& a_operand1, string &a_operand2) */





/**/
/*

NAME

	Instruction::LocationNextInstruction()

SYNOPSIS

	int Instruction::LocationNextInstruction(int a_loc)

	a_loc -> The current location of the instruction.

DESCRIPTION

	This function computes the location of the next instruction based on the opcode.

RETURNS

	Returns the integer position of the next instruction.

*/
/**/
int Instruction::LocationNextInstruction(int a_loc)
{		
	// if define constant, allocate space.
	if (m_OpCode == "ds")
	{
		return a_loc + m_Operand1Value;
	}

	// if org, go to address.
	if (m_OpCode == "org")
	{
		if(m_IsNumericOperand1)
		{
			return m_Operand1Value;
		}
		else
		{
			return a_loc;
		}
	}

	// if else, plus 1.
	return a_loc + 1;
}
/* int Instruction::LocationNextInstruction(int a_loc) */






/**/
/*

NAME

	OperandField()

SYNOPSIS

	static string OperandField(const string &a_operand, SymbolTable &a_symtab)

	a_operand -> the operand that is getting a translation. 
	a_symtab -> symbol table object to have access to the assemblers symbol table.

DESCRIPTION

	This function is a helper function to determine the contents of an operand and helps translate the operands from assembler code to machine language.

RETURNS

	Returns a string of the correctly formated operand for machine language.

*/
/**/
static string OperandField(const string &a_operand, SymbolTable &a_symtab)
{
	// if the operand is empty, operand field is all zeros.
	if (a_operand.empty())
	{
		return "00000";
	}
	
	// if operand is not in the symbol table, record an error and return contents as all question marks.
	int location = 0;
	if (!a_symtab.LookupSymbol(a_operand, location))
	{
		Errors::RecordError("Undefined label: " + a_operand);
		return "?????";
	}
	
	// if the symbol was multiply defined, it is replaced with all question marks. 
	if (location == SymbolTable::multiplyDefinedSymbol)
	{
		return "?????";  
	}
	
	// operand is good, fill location to 5 characters.
	return format("{:05}", location);
}
/* static string OperandField(const string &a_operand, SymbolTable &a_symtab) */






/**/
/*

NAME

	Instruction::FindContents()

SYNOPSIS

	string Instruction::FindContents(SymbolTable &a_symtab)

	a_symtab -> the symbol table of a given assembler.

DESCRIPTION

	This function determines the contents in machine language of the next instruction.

RETURNS

	Returns the contents of the program as a string.

*/
/**/
string Instruction::FindContents(SymbolTable &a_symtab)
{
	// if current instruction is defining a constant return '?' if not numeric and return the operand value otherwise.
	if (m_OpCode == "dc")
	{
		if(!m_IsNumericOperand1)
		{
			return string(12, '?');
		}
		return format("{:012}", m_Operand1Value);
	}

	// if the opCode in machine language format is a valid number, store it in string variable, otherwise it is '?'.
	string opCodeField = "";
	
	if(m_NumOpCode > 0)
	{
		opCodeField = format("{:02}", m_NumOpCode);
	}
	else
	{
		opCodeField = "??";
	}
	
	// return three parts combined together, opcode, operand1, operand2.
	return opCodeField + OperandField(m_Operand1, a_symtab) + OperandField(m_Operand2, a_symtab);
}
/* 	string Instruction::FindContents( SymbolTable &a_symtab) */




