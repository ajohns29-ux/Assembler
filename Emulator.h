//
//		Emulator class, supports the emulation of VC1620 programs. This class stores the memory of the instructions. 
//

// UNIX way of preventing multiple inclusions.
#ifndef _EMULATOR_H      
#define _EMULATOR_H

class Emulator
{
    public:

        // The size of the memory of the Duck2200.
        const static int MEMSZ = 100'000;	
    
        // This function is a consturctor that resizes the emulator to have 100000 spaces all set to 0.
        Emulator();
    
        // inserts data into the memory. 
        bool insertMemory(int a_location, long long a_contents);
    
        // runs the program recorded in memory.
        bool RunProgram();
    
    
    private:

        // Memory for the Duck2200.
        vector<long long> m_memory;  	
};

#endif
