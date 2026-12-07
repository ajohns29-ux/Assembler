//
//		Symbol table class that stores all the symbols and their locations. This class allows full details of symbols in assmbler to be in one place
//

#pragma once


class SymbolTable
{

    public:

        // Add a new symbol to the symbol table.
        void AddSymbol(const string &a_symbol, int a_loc);

        // Display the symbol table.
        void DisplaySymbolTable();

        // Lookup a symbol in the symbol table.
        bool LookupSymbol(const string &a_symbol, int &a_loc);

        // const variable to assign when a symbol is shown more than once.
        static constexpr int multiplyDefinedSymbol = -999;

    private:

        // Actual symbal table, symbol is the key and the location is the value.
        map<string, int> m_symbolTable;

};
