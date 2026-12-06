#include "stdafx.h"
#include "Assembler.h"
#include "Errors.h"


/**/
/*

NAME

	Assmbler::Assembler()

SYNOPSIS

	Assembler::Assembler(int argc, char* argv[]) : m_facc(arg, argv))

	argc -> the number of arguments being passed.
	*argv[] -> an array that holds the name of each argument.
	

DESCRIPTION

	This is a constructor that creates an Assembler object and also creates a file access object for the assembler.
	
RETURNS

	No return value.

*/
/**/
Assembler::Assembler(int argc, char* argv[]) : m_facc(argc, argv)
{
	// Nothing else to do here at this point.
}
/* Assembler::Assembler(int argc, char* argc[] : m_facc(argc, argv) */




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

DESCRIPTION

	This function establishes the location of the labels. Each line is retrieved and parsed to find its instruction type.

RETURNS

	No return value.

*/
/**/
void Assembler::PassI()
{
	// Tracks the location of the instructions to be generated.
	int loc = 0;        

	// Successively process each line of source code.
	for (; ; )
	{
		// Read the next line from the source file.
		string line = "";
		if (!m_facc.GetNextLine(line))
		{
			// Missing an end statement that will be recorded as error in PassII.
			return;
		}

		// Parse the line and get the instruction type.
		Instruction::InstructionType st = m_inst.ParseInstruction(line);

		// If this is an end statement, there is nothing left to do in pass I.
		if (st == Instruction::ST_End)
		{
			return;
		}

		// If this is a comment, assembler will skip it.
		if (st == Instruction::ST_Comment)
		{
			continue;
		}

		// If the instruction has a label, record it and its location in the symbol table.
		if (m_inst.IsLabel())
		{
			// if label already exists, second occurence goes in with const variable, add label and location normally otherwise.
			if (m_symtab.LookupSymbol(m_inst.GetLabel(), loc))
			{
				m_symtab.AddSymbol(m_inst.GetLabel(), SymbolTable::multiplyDefinedSymbol);
			}
			else
			{
				m_symtab.AddSymbol(m_inst.GetLabel(), loc);
			}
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

DESCRIPTION

	This function translates the progam and displays a table of each instructions location, translation, and original line. 

RETURNS

	No return value.

*/
/**/
void Assembler::PassII()
{

	// bring pointer back to beginning of the file with the program.
	m_facc.Rewind();

	// reset errors vector before the start of PassII.
	Errors::InitErrorReporting();

	// location still needs to be calculating to translate the program.
	int loc = 0;

	// print header of translation.
	cout << "Translation of Program:" << endl;
	cout << format("{:<15}{:<15}{:<15}", "Location", "Contents", "Original Statement") << endl;

	// boolean that determines whether the "end" was found.
	bool sawEnd = false;

	// get each line and parse it.
	for (; ; )
	{
		string line = "";
		if (!m_facc.GetNextLine(line))
		{
			// no more lines to retrieve.
			break;
		}

		// parse instruction and determine its instruction type.
		Instruction::InstructionType st = m_inst.ParseInstruction(line);

		// if comment, just print the line without location or contents and display potential errors inside of ParseInstruction.
		if (st == Instruction::ST_Comment)
		{
			cout << format("{:<15}{:<15}{:<15}", "", "", line) << endl;
			Errors::DisplayErrors();
			Errors::InitErrorReporting();
			continue;
		}

		// if instruction is end statment, check if it is actually the last line.
		if (st == Instruction::ST_End)
		{
			// "end" was seen, print line without a location or translation, and print potential errors found in ParseInstruction.
			sawEnd = true;
			cout << format("{:<15}{:<15}{:<15}", "", "", line) << endl;
			Errors::DisplayErrors();
			Errors::InitErrorReporting();

			// create boolean to determine whether the end statement was at the end.
			bool extra = false;

			// go through any remaining lines of the program using a temp string.
			string nextLine = "";
			while (m_facc.GetNextLine(nextLine))
			{
				if (m_inst.ParseInstruction(nextLine) != Instruction::ST_Comment)
				{
					// line of code below the end instruction that is not a comment, not allowed.
					extra = true;
					break;
				}
			}

			// ParseInstrucion above may have added errors for lines that don't print in the translation, so reset the vector of errors.
			Errors::InitErrorReporting();

			// if there is a non comment line after the end instruction record an error. 
			if(extra)
			{
				Errors::RecordError("END must be last statement");
			}

			// display it and reset vector of errors for next instruction.
			Errors::DisplayErrors();
			Errors::InitErrorReporting();
			break;
		}

		// if the current instruction has a label, check if it is defined twice. 
		if (m_inst.IsLabel())
		{
			// create temp int to hold location of variable, if it equals constant of mutiply defined symbols record an error.
			int labelLoc = 0;
			if (m_symtab.LookupSymbol(m_inst.GetLabel(), labelLoc) && labelLoc == SymbolTable::multiplyDefinedSymbol)
			{
				Errors::RecordError(m_inst.GetLabel() + " is defined more than once in the program.");
			}
		}

		// if the string has contents, find them.
		string contents = "";
		if (m_inst.HasContents())
		{
			contents = m_inst.FindContents(m_symtab);

			// if contents does not contain '?', try to insert it into memory with its location.
			if (contents.find('?') == string::npos)
			{
				if(!m_emul.insertMemory(loc, stoll(contents)))
				{
					// current location is not in range for the computer, record error message.
					Errors::RecordError("Insufficient memory after line: " + line);
				}
			}
		}

		// print current instruction's location, contents / translation, and orginal statement into the table.
		cout << format("{:<15}{:<15}{:<15}", loc, contents, line) << endl;

		// find the location of the next instruction.
		loc = m_inst.LocationNextInstruction(loc);

		// if the location found is larger than the computer memory space, record an error. 
		if (loc >= Emulator::MEMSZ)
		{
			Errors::RecordError("Too small of memory size to translate program.");
		}

		// print any errors in vector and remove them. 
		Errors::DisplayErrors();
		Errors::InitErrorReporting();
	}

	// end was not seen, display error and reset the vector.
	if (!sawEnd)
	{
		Errors::RecordError("Missing end statement.");
		Errors::DisplayErrors();
		Errors::InitErrorReporting();
	}

	// add divider between translation and emulator.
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

DESCRIPTION

	This function calls the current Assembler's symbol table object to display the symbols in the symbol table. 

RETURNS

	No return value.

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

DESCRIPTION

	This function calls the current Assembler's emulator to run the program it has in memory only if it is error free.
	
RETURNS

	No return value.

*/
/**/
void Assembler::RunProgramInEmulator()
{
	// if the assembler had any errors after running PassII, emulator is skipped.
	if(Errors::HasErrors())
	{
		cout << "Errors found, emulation skipped." << endl;
		return;
	}

	// no errors, print emulation.
	m_emul.RunProgram();
}

