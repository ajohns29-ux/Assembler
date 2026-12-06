//
// Class to manage error reporting. This class that holds errors while running the assembler.
//

// avoids multiple inclusions of Errors.h 
#ifndef _ERRORS_H    
#define _ERRORS_H

#include <string>
#include <vector>

class Errors
{

    public:
    
        // Initializes error reports.
        static void InitErrorReporting();
    
        // Records an error message.
        static void RecordError(string a_emsg);
    
        // Displays the collected error message.
        static void DisplayErrors();

        // determines whether the assembler has errors. 
        static bool HasErrors();
    
    private:

        // vector to holds the errors of the assembler.
        static vector<string> m_ErrorMsgs;

        // boolean to check whether an error has been recorded.
        static bool m_Errors;

};
#endif
