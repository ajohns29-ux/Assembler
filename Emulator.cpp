#include "stdafx.h"
#include "Emulator.h"


/**/
  /*

  NAME

    Emulator::Emulator()

  SYNOPSIS

     Emulator::Emulator()

  DESCRIPTION

     This function is a constructor that resizes the emulator to have 100,000 spaces all set to 0.

  RETURNS

     No return value.

  */
  /**/
Emulator::Emulator()
{
    m_memory.resize(MEMSZ, 0);
}
/* Emulator::Emulator() */




/**/
  /*

  NAME

    Emulator::insertMemory()

  SYNOPSIS

    bool Emulator::insertMemory( int a_location, long long a_contents )

      a_location -> the location where the contents will be stored.
      a_contents -> value to be recorded into memory.

  DESCRIPTION

      This function inserts data into the memory location of the emulator.

  RETURNS

      Returns true if the insertion was successful and returns false if the location arguments is out of the bounds of memory.

  */
  /**/
bool Emulator::insertMemory(int a_location, long long a_contents)
{
    // if the argument that represents the location is not in the correct range, return false and do nothing. 
    if (a_location < 0 || a_location >= MEMSZ)
    {
        return false;
    }

    // argument that represents the location is in correct range, add location and contents to memory and return true.
    m_memory[a_location] = a_contents;
    return true;
}
/*     bool Emulator::insertMemory( int a_location, long long a_contents ) */



/**/
   /*

   NAME

    Emulator::RunProgram( )

   SYNOPSIS

    bool Emulator::RunProgram( )

   DESCRIPTION

       This function runs the program recorded in memory. Each line in memory is split into its parts and the opcode dertermines what happens to the operands.

   RETURNS

       Returns true if the program runs completly through and returns false if the program in memory contains errors.

   */
   /**/
bool Emulator::RunProgram()
{
    // each time the program runs, the location of the first instruction starts at 100.
    int loc = 100;

    // print header and loop through memory.
    cout << "Results from emulating program:" << endl;
    while (true)
    {
        // if current location is outside bounds, print error and exit emulation.
        if (loc < 0 || loc >= MEMSZ)
        {
            cout << "Program ran outside of memory." << endl;
            return false;
        }
      
        // insert instruction into memory and define the parts of the instruction
        long long instr = m_memory[loc];
        int opcode = int(instr / 10'000'000'000LL);
        int operand1 = int(instr / 100'000 % 100'000);
        int operand2 = int(instr % 100'000);

        // determine where next location will be in memory based on the opcode
        switch (opcode)
        {
          case 1:
              // addition, result goes into operand1.
              m_memory[operand1] += m_memory[operand2];
              loc++;
              continue;
          case 2:
              // subtraction, result goes into operand1.
              m_memory[operand1] -= m_memory[operand2];
              loc++;
              continue;
          case 3:
              // multiplication, result goes into operand1.
              m_memory[operand1] *= m_memory[operand2];
              loc++;
              continue;
          case 4:
              // check division by zero, exit emulator before it happens.
              if (m_memory[operand2] == 0)
              {
                  cout << "Division by zero error." << endl;
                  return false;
              }
              // division, result goes into operand1.
              m_memory[operand1] /= m_memory[operand2];
              loc++;
              continue;
          case 5:
              // copy, contents of operand2 goes into operand1.
              m_memory[operand1] = m_memory[operand2];
              loc++;
              continue;
          case 7:
              // read, user input goes into operand1.
              cout << "? ";
              cin >> m_memory[operand1];
              loc++;
              continue;
          case 8:
              // write, contents of operand1 are displayed.
              cout << m_memory[operand1] << endl;
              loc++;
              continue;
          case 9:
              // go to address of operand1.
              loc = operand1;
              continue;
          case 10:
              // if contents of operand2 are less than zero, go to location of operand1.
              if (m_memory[operand2] < 0)
              {
                  loc = operand1;
              }
              else
              {
                  loc++;
              }
              continue;
          case 11:
              // if contents of operand2 are equal to zero, go to location of operand1.
              if (m_memory[operand2] == 0)
              {
                  loc = operand1;
              }
              else
              {
                  loc++;
              }
              continue;
          case 12:
              // if contents of operand2 are greater than zero, go to location of operand1.
              if (m_memory[operand2] > 0)
              {
                  loc = operand1;
              }
              else
              {
                  loc++;
              }
              continue;
          case 13:
              // emulator print was a success. 
              cout << "End of emulation" << endl;
              return true;
          default:
              break;
        }

        // while loop was broken, emulator failed. 
        cout << "Emulator failed to complete." << endl;
        return false;
    }
}
/*   bool Emulator::RunProgram( ) */
