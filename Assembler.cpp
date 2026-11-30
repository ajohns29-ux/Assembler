//
//      Implementation of the Assembler class.
//
#include "stdafx.h"
#include "Assembler.h"
#include "Errors.h"

// Constructor for the assembler.  Note: we are passing argc and argv to the file access constructor.
// See main program.  
Assembler::Assembler(int argc, char* argv[]) : m_facc(argc, argv)
{
	// Nothing else to do here at this point.
}

// Destructor currently does nothing.  You might need to add something as you develope this project.  If not, we can delete it.
Assembler::~Assembler()
{
}




/**/
/*

NAME

	Assmbler::PassI()

SYNOPSIS

	void Assembler::PassI()

DESRIPTION

	This function establishes the location of the labels. Each line is retrieved and parsed to find its instruction type.

RETURNS

	No return value

*/
/**/
void Assembler::PassI()
{
	int loc = 0;        // Tracks the location of the instructions to be generated.

	// Successively process each line of source code.
	for (; ; )
	{
		// Read the next line from the source file.
		string line = "";
		if (!m_facc.GetNextLine(line))
		{
			// If there are no more lines, we are missing an end statement.
			// We will let this error be reported by Pass II.
			return;
		}

		// Parse the line and get the instruction type.
		Instruction::InstructionType st = m_inst.ParseInstruction(line);

		// If this is an end statement, there is nothing left to do in pass I.
		// Pass II will determine if the end is the last statement and report an error if it isn't.
		if (st == Instruction::ST_End)
		{
			return;
		}

		// Labels can only be on machine language and assembler language
		// instructions.  So, skip comments.
		if (st == Instruction::ST_Comment)
		{
			continue;
		}

		// If the instruction has a label, record it and its location in the
		// symbol table.
		if (m_inst.IsLabel())
		{
			m_symtab.AddSymbol(m_inst.GetLabel(), loc);
		}

		// Compute the location of the next instruction.
		loc = m_inst.LocationNextInstruction(loc);
	}
}
/* void Assembler::PassI() */




/**/
/*

NAME

	Assmbler::PassII()

SYNOPSIS

	void Assembler::PassII()

DESRIPTION

	This function runs the progam with the symbols and their locations known.

RETURNS

	No return value

*/
/**/
void Assembler::PassII()
{

	// bring pointer back to beginning before start
	m_facc.Rewind();

	int loc = 0;

	// print header of translation
	cout << "Translation of Program:" << endl;
	cout << format("{:<15}{:^15}{:>15}", "Location", "Contents", "Original Statement") << endl;

	// get each line and parse it
	for (; ; )
	{
		string line = "";
		if (!m_facc.GetNextLine(line))
		{
			// no more lines to retrieve 
			return;
		}

		Instruction::InstructionType st = m_inst.ParseInstruction(line);

		// if comment, just print the line and continue
		if (st == Instruction::ST_Comment)
		{
			cout << format("{:<15}{:<15}{:<15}", "", "", line) << endl;
			continue;
		}

		// if instruction is end statment, check if it is actually the last line
		if (st == Instruction::ST_End)
		{
			cout << format("{:<15}{:<15}{:<15}", "", "", line) << endl;
			string nextLine = "";
			if (m_facc.GetNextLine(nextLine))
			{
				// record error
			}
		}

		// determine the contents of the instruction
		// print loc, contents, line
		// insert loc and contents into memory
		long long contents = m_inst.FindContents();

		cout << format("{:<15}{:^15}{:>15}", loc, contents, line) << endl;

		loc = m_inst.LocationNextInstruction(loc);
	}

	// Add the press to enter to continue
	cout << string(50, '_') << endl;

	cout << endl << "Press Enter to continue...";
	string userInput;
	getline(cin, userInput);
}
/* void Assembler::PassII() */




/**/
/*

NAME

	Assmbler::DisplaySymbolTable()

SYNOPSIS

	void Assembler::DisplaySymbolTable()

DESRIPTION

	This function displays the symbols in the symbol table for the current Assembler.

RETURNS

	No return value

*/
/**/
void Assembler::DisplaySymbolTable()
{
	m_symtab.DisplaySymbolTable();
}
/* void Assembler::DisplaySymbolTable() */


/**/
/*

NAME

	Assembler::RunProgrsmInEmulator()

SYNOPSIS

	void Assembler::RunProgramInEmulator()

DESRIPTION

	This function emulates the program and allows for the VC1620 to run machine language code.

RETURNS

	No return value

*/
/**/
void Assembler::RunProgramInEmulator()
{
	m_emul.RunProgram();
}




/**/
/*

NAME

	Assembler::FindContents()

SYNOPSIS

	long long Assembler::FindContents()

DESRIPTION

	This function determines the contents in machine language of the next instruction.

RETURNS

	Returns the contents of the program as a long long.

*/
/**/
long long Assembler::FindContents()
{

	// allow opcode to be non case sensitive 
	for (char& c : m_OpCode)
	{
		c = tolower(static_cast<unsigned char>(c));
	}

	// create array of opcodes and find opcode numeric value
	static const string opCodeArray[] = { "dc", "add", "sub", "mult", "div", "", "copy", "read", "write", "b", "bm", "bz", "bp", "halt" };
	const int noOptCode = 14;
	int opCodeNum = noOptCode;

	string t_OpCode = "";
	string t_Operand1 = "";
	string t_Operand2 = "";

	for (int i = 0; i <= 13; i++)
	{
		if (m_OpCode == opCodeArray[i])
		{
			opCodeNum = 5;
		}
	}

	// no op code error
	if (opCodeNum == 5 || opCodeNum == noOptCode)
	{

	}

	// find the location of both operands using symbol table
	int opOneNum = 0;
	int opTwoNum = 0;



	m_symtab.LookupSymbol(m_Operand1, opOneNum);
	m_symtab.LookupSymbol(m_Operand2, opTwoNum);

	string contents = format("{:0>2}{:0>5}{:0>5}", to_string(opCodeNum), to_string(opOneNum), to_string(opTwoNum));

	return stoll(contents);

}
/* 	long long Assembler::FindContents() */
