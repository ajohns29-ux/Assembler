//
//		Implementation of the symbol table class.  This is the format I want for commenting functions.
//
#include "stdafx.h"
#include "SymTab.h"

/*
NAME

    SymbolTable::AddSymbol()

SYNOPSIS

    void SymbolTable::AddSymbol( const string &a_symbol, int a_loc )

    a_symbol -> The name of the symbol to be added to the symbol table.
    a_loc -> the location to be associated with the symbol.

DESCRIPTION

    This function will place the symbol "a_symbol" and its location "a_loc" in the symbol table.

RETURNS

    No return value

*/
void SymbolTable::AddSymbol(const string& a_symbol, const int a_loc)
{
    // // If the symbol is already in the symbol table, record it as multiply defined.
    // map<string, int>::iterator st = m_symbolTable.find(a_symbol);
    // if (st != m_symbolTable.end())
    // {
    //     st->second = multiplyDefinedSymbol;
    //     return;
    // }

    // Add the symbol and location into the map
    m_symbolTable[a_symbol] = a_loc;
}
/* void SymbolTable::AddSymbol( const string &a_symbol, int a_loc ) */





/*
NAME

    SymbolTable::DisplaySymbolTable()

SYNOPSIS

    void SymbolTable::DisplaySymbolTable()

DESCRIPTION

    This function displays a table with each symbol along with its location.

RETURNS

    No return value

*/
void SymbolTable::DisplaySymbolTable()
{
    // define constant iterator and variable to count and print the symbol number 
    int symbolNumber = 0;

    // print the columns of the symbol table along with the conents of the map using the iterator
    cout << "Symbol Table:" << endl;
    cout << format("{:<12}{:<12}{:<12}", "Symbol #", "Symbol", "Location") << endl;
    for (auto p = m_symbolTable.cbegin(); p != m_symbolTable.cend(); p++)
    {
        cout << format("{:<12}{:<12}{:<12}", symbolNumber, p->first, p->second) << endl;
        symbolNumber++;
    }

    // Add the press to enter to continue
    cout << string(50, '_') << endl;

    cout << endl << "Press Enter to continue...";
    string userInput;
    getline(cin, userInput);

}
/*  void SymbolTable::DisplaySymbolTable() */




/*
NAME

    SymbolTable::LookupSymbol()

SYNOPSIS

    bool SymbolTable::LookupSymbol( const string &a_symbol, int &a_loc )

    &a_symbol -> the symbol that is going to be looked up
    &a_loc -> the location that the symbol is found in

DESCRIPTION

    This function looks up a symbol in the symbol table and stores the location inside a_loc.

RETURNS

    Returns true if the symbol exists, returns false if it does not.

*/
bool SymbolTable::LookupSymbol(const string& a_symbol, int& a_loc)
{
    // iterate through symbol table 
    for (auto p = m_symbolTable.cbegin(); p != m_symbolTable.cend(); p++)
    {
        if(a_symbol = p->first)
        {
            a_loc = p->second;
            return true;
        }
    }
    return false;
}
/* bool SymbolTable::LookupSymbol( const string &a_symbol, int &a_loc) */
