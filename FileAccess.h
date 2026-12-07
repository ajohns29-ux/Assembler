//
//		File access to source file and retrieve each line using fstream. This class allows program to access and read the file that holds the VC1620 code.
//

// This is the way that multiple inclusions are defended against often used in UNIX
#ifndef _FILEACCESS_H 
#define _FILEACCESS_H  

#include <fstream>
#include <stdlib.h>
#include <string>

class FileAccess
{
    public:
    
        // Opens the file.
        FileAccess(int argc, char* argv[]);
    
        // Closes the file.
        ~FileAccess();
    
        // Get the next line from the source file and returns true if there is one.
        bool GetNextLine(string &a_line);
    
        // Put the file pointer back to the beginning of the file.
        void Rewind();
    
    private:

        // Source file object to help read the input file.
        ifstream m_sfile;		
};
#endif
