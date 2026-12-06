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
    for (const string& error : m_ErrorMsgs)
    {
        cout << error << endl;
    }
}
/*  void Errors::DisplayErrors */




/**/
  /*

  NAME

    Errors::RecordError()

  SYNOPSIS

     void Errors::RecordError( string a_emsg )

     a_emsg -> an error message that will be added to the vector of errors

  DESCRIPTION

      This function takes an error message and records it to an vector of errors.

  RETURNS

     No return value.

  */
  /**/
void Errors::RecordError(string a_emsg)
{
    // ad string to vector
    m_ErrorMsgs.push_back(a_emsg);

    m_Errors = true;
}
/*  void RecordError( string a_emsg ) */




/**/
  /*

  NAME

    Errors::InitErrorReporting()()

  SYNOPSIS

    void Errors::InitErrorReporting()

  DESCRIPTION

      This function initializes error reports.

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



bool Errors::HasErrors()
{
    return m_Errors;
}
