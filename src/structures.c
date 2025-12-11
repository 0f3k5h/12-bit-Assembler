/*
structures.c:
Implement functions operate on the structures
defined in other files.
*/

#include "structures.h"

/*Macros*/
/*Print error for duplicate label definition*/
#define DOUBLE_LABEL_DEFINITION(filename, lineCount, name)\
    printf("Error at %s line %d: Double definition of label %s\n", filename, lineCount, name);\
    return;

/*Insert a new label to the labels list*/
void insert_label(Label *labelsTable, char *name, int address , int lineCount) {
    /*Allocate memory*/
    Label current;
    Label newLabel = label_create();

    /*Initialize the label node values according to the input arguments*/
    label_set_name(newLabel, name);
    label_set_address(newLabel, address);
    label_set_next(newLabel, NULL);
    label_set_lineNumber(newLabel, lineCount);

    /*Insert the label at the end of the linked list*/
    if (*labelsTable == NULL) {
        *labelsTable = newLabel;
    }
    else {
        current = *labelsTable;
        while (label_get_next(current) != NULL) {
            current = label_get_next(current);
        }
        label_set_next(current, newLabel);
    }
}

/*Insert a new entry to the entries list*/
void insert_entry(Entry *entriesTable, char *name, char *filename, int lineCount) {
    /*Allocate memory*/
    Entry current;
    Entry newEntry = entry_create();

    /*Initialize the entry node values according to the input arguments*/
    entry_set_name(newEntry, name);
    entry_set_next(newEntry, NULL);
    entry_set_lineNumber(newEntry, lineCount);

    /*Insert the entry at the end of the linked list*/
    if (*entriesTable == NULL) {
        *entriesTable = newEntry;
    }
    else {
        current = *entriesTable;
        while (entry_get_next(current) != NULL) {
            current = entry_get_next(current);
        }
        entry_set_next(current, newEntry);
    }
}

/*Return 1 if the given symbol is already defined in the symbol table,
 0 otherwise.*/
static int is_symbol_defined(Symbol symbolTable, char *name, int type){
    /*Iterate on the symbols list*/
    Symbol current = symbolTable;
    while (current != NULL) {

        /*Skip duplicates check between two external symbols*/
        if (!strcmp(symbol_get_name(current), name) &&
            !(type == EXTERNAL && symbol_get_type(current) == EXTERNAL)) {
            return TRUE;
        }
        current = symbol_get_next(current);
    }
    return FALSE;
}
/*Insert a new symbol to the symbol table*/
void insert_symbol(Symbol *symbolTable, char *name, int value, int type,
                   int section, char *filename, int lineCount) {
    /*Allocate memory*/
    Symbol current;
    Symbol newSymbol = symbol_create();

    /*Check if the symbol is already in the list*/
    if(is_symbol_defined(*symbolTable, name, type)) {
        DOUBLE_LABEL_DEFINITION(filename, lineCount, name)
    }

    /*Initialize the symbol node values according to the input arguments*/
    symbol_set_name(newSymbol, name);
    symbol_set_value(newSymbol, value);
    symbol_set_type(newSymbol, type);
    symbol_set_section(newSymbol, section);
    symbol_set_next(newSymbol, NULL);

    /*Insert the symbol at the end of the linked list*/
    if (*symbolTable == NULL) {
        *symbolTable = newSymbol;
    }
    else {
        current = *symbolTable;
        while (symbol_get_next(current) != NULL) {
            current = symbol_get_next(current);
        }
        symbol_set_next(current, newSymbol);
    }
}

/*Update the data symbols with the value of the code section size*/
void update_symbol_table(Symbol *symbolTable, int codeSectionSize) {
    /*Copy the symbol table*/
    Symbol current = *symbolTable;

    /*Update every data symbol*/
    while (current != NULL) {
        if(symbol_get_section(current) == DATA_SECTION) {
            symbol_set_value(current, symbol_get_value(current)+codeSectionSize);
        }
        current = symbol_get_next(current);
    }
}

/*Insert a new extern to the externals table*/
void insert_extern(Extern *externalsTable, char *name, int useAddress) {
    /*Allocate memory*/
    Extern current;
    Extern newExtern = extern_create();

    /*Initialize the extern node values according to the input arguments*/
    extern_set_name(newExtern, name);
    extern_set_useAddress(newExtern, useAddress);
    extern_set_next(newExtern, NULL);

    /*Insert the extern at the end of the linked list*/
    if (*externalsTable == NULL) {
        *externalsTable = newExtern;
    }
    else {
        current = *externalsTable;
        while (extern_get_next(current) != NULL) {
            current = extern_get_next(current);
        }
        extern_set_next(current, newExtern);
    }
}