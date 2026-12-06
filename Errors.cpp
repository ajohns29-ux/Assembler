#include "stdafx.h"
#include "Errors.h"

// declare a vector of error messages and boolean to see if errors have been detected.
vector<string> Errors::m_ErrorMsgs;
bool Errors::m_Errors = false;



/**/
  /*

  NAME

    Errors::DisplayErrors()

  SYNOPSIS

    void Errors::DisplayErrors()

  DESCRIPTION

      This function displays the collected error messages.

  RETURNS

     No return value.

  */
  /**/
void Errors::DisplayErrors()
{
    // loop through vector of error messages and print them. 
    for (const string& error : m_ErrorMsgs)
    {
        cout << error << endl;
    }
}
/*  void Errors::DisplayErrors() */




/**/
  /*

  NAME

    Errors::RecordError()

  SYNOPSIS

     void Errors::RecordError( string a_emsg )

     a_emsg -> an error message that will be added to the vector of errors.

  DESCRIPTION

      This function takes an error message and records it to an vector of errors.

  RETURNS

     No return value.

  */
  /**/
void Errors::RecordError(string a_emsg)
{
    // add string to vector of errors.
    m_ErrorMsgs.push_back(a_emsg);

    // boolean is true since there was an error in the program.
    m_Errors = true;
}
/*  void RecordError( string a_emsg ) */




/**/
  /*

  NAME

    Errors::InitErrorReporting()

  SYNOPSIS

    void Errors::InitErrorReporting()

  DESCRIPTION

      This function initializes error reports by resetting the vector of error messages.

  RETURNS

     No return value.

  */
  /**/
void Errors::InitErrorReporting()
{
    // reset vector full of error messages
    m_ErrorMsgs.clear();
}
/*  void Errors::InitErrorReporting() */






/**/
  /*

  NAME

    Errors::HasErrors()

  SYNOPSIS

    bool Errors::HasErrors()

  DESCRIPTION

    This function determines whether the RecordErrors function has been called. 

  RETURNS

    Returns true if function has been called and errors exist in program, returns false if it has not and errors do not exist in program.

  */
  /**/
bool Errors::HasErrors()
{
    return m_Errors;
}
/*  void Errors::InitErrorReporting() */

