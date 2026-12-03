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

	This function is a constructor to initialize a instruction object.

RETURNS

	No return value.

*/
/**/
Instruction::Instruction()
{
	m_NumOpCode = 0;
	m_type = ST_Comment;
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

	Instruction::InstructionType Instruction::ParseInstruction( string a_line )

	a_line -> the current line to be parsed

DESCRIPTION

	This function determines the instruction type of an instruction by parsing it into its parts.

RETURNS

	Returns the type of instruction the current line is. This means a comment, end, machine language, or assembly instruction.

*/
/**/
Instruction::InstructionType Instruction::ParseInstruction(string a_line)
{
	// remove comments from instruction
	string line = RemoveComment(a_line);

	// Break line into lable, opt code, and up two operands
	if (!ParseLine(line, m_Label, m_OpCode, m_Operand1, m_Operand2))
	{
		Errors::RecordError("Extra statement elements.");
	}

	// allow opcode case non sensitivity
	for (char& c : m_OpCode)
	{
		c = tolower(static_cast<unsigned char>(c));
	}

	// determine whether opcode is numeric or not
	m_NumOpCode = 0;
	m_Operand1Value = 0;
	m_IsNumericOperand1 = false;

	if (!m_Label.empty() && !isalpha(static_cast<unsigned char>(m_Label[0])))
	{
		Errors::RecordError(m_Label + " is not a valid label and must begin with a letter.");
	}

	if (m_OpCode.empty())
	{
		if (!m_Label.empty())
		{
			Errors::RecordError("Op Code not found.");
		}
		return Instruction::ST_Comment;
	}

	// if the opcode has end, the instuction is the end instruction
	if (m_OpCode == "end")
	{
		return Instruction::ST_End;
	}

	if (m_OpCode == "ds" || m_OpCode == "org" || m_OpCode == "dc")
	{
		int status = 0;

		if (m_Operand1.empty())
		{
			status = 1;
		}

		for (char c : m_Operand1)
		{
			if (!isdigit(static_cast<unsigned char>(c)))
			{
				status = 1;
			}
		}

		size_t firstOpPos = m_Operand1.find_first_not_of('0');

		string trimmed = "";

		if (firstOpPos == string::npos)
		{
			trimmed = "0";
		}
		else
		{
			trimmed = m_Operand1.substr(firstOpPos);
		}

		if (trimmed.size() > 5)
		{
			status = 2;
		}

		m_Operand1Value = stoi(trimmed);


		if (m_Operand1.empty())
		{
			Errors::RecordError("Missing operand for " + m_OpCode);
		}
		else
		{
			if (status == 1)
			{
				Errors::RecordError("Operand of " + m_OpCode + " must be a number.");
			}
			else
			{
				if (status == 2)
				{
					Errors::RecordError("Operand of " + m_OpCode + " is too large.");
				}
			}
		}

		if (!m_Operand2.empty())
		{
			Errors::RecordError("Extra Operands for: " + line);
		}

		m_IsNumericOperand1 = (status == 0);

		return ST_AssemblerInstr;
	}

	// must be machine language, find numeric opcode with map
	static const map<string, OpInfo> machineOpCodes = { {"add", {1,2}}, {"sub", {2,2}}, {"mult", {3,2}}, {"div", {4,2}}, {"copy", {5,2}},
		{"read", {7,1}}, {"write", {8,1}}, {"b", {9,1}}, {"bm", {10,2}}, {"bz", {11,2}}, {"bp", {12,2}}, {"halt", {13,0}} };

	auto p = machineOpCodes.find(m_OpCode);
	if (p == machineOpCodes.end())
	{
		Errors::RecordError("Illegal operation code " + m_OpCode);
		return ST_MachineLanguage;
	}

	m_NumOpCode = p->second.code;
	
	if (m_NumOpCode == 0)
	{
		Errors::RecordError("Illegal op code: " + m_OpCode);
		return ST_MachineLanguage;
	}

	int count = (!m_Operand1.empty()) + (!m_Operand2.empty());

	if (count < p->second.operands)
	{
		Errors::RecordError("Missing operands.");
	}

	if (count > p->second.operands)
	{
		Errors::RecordError("Extra operands.");
	}

	if (!m_Operand1.empty() && !isalpha(static_cast<unsigned char>(m_Operand1[0])))
	{
		Errors::RecordError("Operand 1 must be symbolic.");
	}

	if (!m_Operand2.empty() && !isalpha(static_cast<unsigned char>(m_Operand2[0])))
	{
		Errors::RecordError("Operand 2 must be symbolic.");
	}

	return ST_MachineLanguage;

	}
		/* Instruction::InstructionType Instruction::ParseInstruction( string a_line ) */





		/**/
		/*

		NAME

			Instruction::RemoveComment()

		SYNOPSIS

			string Instruction::RemoveComment(const string& a_line)

			&a_line -> current instruction that may have a comment

		DESCRIPTION

			This function removes the comments from the current instruction by finding the semicolon and removing everything after it.

		RETURNS

			Returns a string of the same instruction without the comment.

		*/
		/**/
		string Instruction::RemoveComment(const string& a_line)
	{
		size_t pos = a_line.find(';');

		if (pos == string::npos)
		{
			return a_line;
		}
		string temp = a_line;

		return temp.erase(pos);
	}
	/* string Instruction::RemoveComment(const string& a_line) */





	/**/
	/*

	NAME

		Instruction::ParseLine()

	SYNOPSIS

		bool Instruction::ParseLine(string a_line, string &a_label, string& a_opcode, string& a_operand1, string &a_operand2)

		a_line -> current line of instruction
		&a_label -> variable to store the label of the instruction
		&a_opcode -> variable to store the opcode of the instruction
		&a_operand1 -> variable to store the first operand of the instruction
		&a_operand2 -> variable to store the seconds operand of the instruction

	DESCRIPTION

		This function parses a line into label, opcode, and operands using istringstream.

	RETURNS

		Returns true if the second operand was the end of the instruction and returns false if the second operand was not at the end of the instruction. In other words, the function returns if the current instruction is in the correct format.

	*/
	/**/
	bool Instruction::ParseLine(string a_line, string& a_label, string& a_opcode, string& a_operand1, string& a_operand2)
	{
		// Replace commas with blanks.  I will leave this for you to figure out how to do it.
		replace(a_line.begin(), a_line.end(), ',', ' ');

		// create istring stream object with line and declare string arguments 
		istringstream ins(a_line);
		a_label = a_opcode = a_operand1 = a_operand2 = "";

		// if there is no instruction, nothing to parse
		if (a_line.empty()) return true;

		string extra = "";

		// if first character is not a space or a tab, there is a label
		// using istringstream object, retrieve the label, opcode, and operands
		if (a_line[0] != ' ' && a_line[0] != '\t')
		{
			ins >> a_label;
		}
		ins >> a_opcode >> a_operand1 >> a_operand2 >> extra;

		return extra == "";
	}
	/* bool Instruction::ParseLine(string a_line, string &a_label, string& a_opcode, string& a_operand1, string &a_operand2 ) */





	/**/
	/*

	NAME

		Instruction::LocationNextInstruction()

	SYNOPSIS

		int Instruction::LocationNextInstruction( int a_loc )

		a_loc -> The current location of the instruction

	DESCRIPTION

		This function computes the location of the next instruction based on the opcode.

	RETURNS

		Returns the integer position of the next instruction.

	*/
	/**/
	int Instruction::LocationNextInstruction(int a_loc)
	{
		// turn the first operand into a integer, only if it is a number
		int opInt = 0;

		if (!m_Operand1.empty() && isdigit(static_cast<unsigned char>(m_Operand1[0])))
		{
			// operand 1 is a digit, translate to integer
			opInt = stoi(m_Operand1);
		}

		// if define constant, allocate space 
		if (m_OpCode == "ds")
		{
			return a_loc + opInt;
		}

		// if org, go to address
		if (m_OpCode == "org")
		{
			return opInt;
		}

		// if else, plus 1
		return a_loc + 1;
	}
	/* int Instruction::LocationNextInstruction( int a_loc ) */





	/**/
	/*

	NAME

		Instruction::FindContents()

	SYNOPSIS

		long long Instruction::FindContents( SymbolTable &a_symtab )

		a_symtab -> the symbol table of a given assembler

	DESCRIPTION

		This function determines the contents in machine language of the next instruction.

	RETURNS

		Returns the contents of the program as a long long.

	*/
	/**/
	long long Instruction::FindContents(SymbolTable& a_symtab)
	{
		// if current instruction is defining a constant just return the value of the constant
		if (m_OpCode == "dc")
		{
			return m_Operand1Value;
		}

		// if operands have values, retrieve them from symbol table
		int opOneNum = 0;
		int opTwoNum = 0;

		if (!m_Operand1.empty() && !a_symtab.LookupSymbol(m_Operand1, opOneNum))
		{
			Errors::RecordError("Undefined label: " + m_Operand1);
		}

		if (!m_Operand2.empty() && !a_symtab.LookupSymbol(m_Operand2, opTwoNum))
		{
			Errors::RecordError("Undefined label: " + m_Operand2);
		}

		if (opOneNum == SymbolTable::multiplyDefinedSymbol)
		{
			opOneNum = 0;
		}

		if (opTwoNum == SymbolTable::multiplyDefinedSymbol)
		{
			opTwoNum = 0;
		}

		// combine opcode, operand1, operand2 and return
		return (m_NumOpCode * 10'000'000'000LL) + (opOneNum * 100'000LL) + opTwoNum;

	}
	/* 	long long Instruction::FindContents( SymbolTable &a_symtab) */

