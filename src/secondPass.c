/*
secondPass.c:
Perform the second pass of the assembler on the input file.
If encounter any errors it will print them to the screen.
After the end of the second pass the code and data arrays
should have the encoding of the all words and the full content
of the data structures for creating the output files.
*/

#include "secondPass.h"

/*Macros*/
#define UNDEFINED_ENTRY 1
#define UNDEFINED_LABEL 1
#define EXTERNAL_LABEL_CODING "000000000001"
#define BINARY_LABEL_ADDRESS_LSB 9
#define VALID_CODE 0
/*Print error in the case of an entry instruction with undefined label*/
#define UNDEFINED_ENTRY_DEFINITION(filename, lineCount)\
    printf("Error at %s line %d: An entry definition of undefined label\n", filename, lineCount);
/*Print error in the case of a use of undefined label*/
#define UNDEFINED_LABEL_USE(filename, lineCount)\
    printf("Error at %s line %d: A use of undefined label\n", filename, lineCount);
/*Print error in the case of an entry instruction with an external label*/
#define ERROR_ENTRY_EXTERN(filename, lineCount)\
    printf("Error at %s line %d: Extern label cannot be an entry\n", filename, lineCount);\
    return ERROR;
/*Add to word the A,R,E bits represented relocatable word*/
#define ADD_RELOCATABLE_A_R_E_BITS(word)\
    word[A_R_E_LSB] = '0';\
    word[A_R_E_MSB] = '1';

/*Insert to word the binary representation of an address of a label
to bits 0-9*/
static void label_address_to_binary_word(int address, char word[WORD_SIZE]) {
    int i;
    int bit;
    /*Add A,R,E bits*/
    ADD_RELOCATABLE_A_R_E_BITS(word)

    /*Convert the address to binary and insert it to word*/
    for (i = BINARY_LABEL_ADDRESS_LSB; i >= 0; i--) {
        bit = address % 2;
        word[i] = (char)(bit + '0');
        address /= 2;
    }
}

/*Update the encoding of all the label uses found in the input file*/
static void update_labels_coding(Label labelsTable, Symbol symbolTable, char codeArr[MEMORY_SIZE][WORD_SIZE]) {
    /*Initialize variables*/
    Label currentLabel = labelsTable;
    Symbol currentSymbol;
    char word[WORD_SIZE];
    int labelAddressCopy;
    int found = 1;

    /*Iterate on the labels list*/
    while ((currentLabel != NULL) && found) {
        currentSymbol = symbolTable;
        found = 0;
        /*Iterate on the labels list*/
        while((currentSymbol != NULL) && !found){
            /*If the label's name match the symbol's name*/
            if(!strcmp(label_get_name(currentLabel), symbol_get_name(currentSymbol))) {
                labelAddressCopy = label_get_address(currentLabel);
                /*If the label is external*/
                if(symbol_get_type(currentSymbol) == EXTERNAL) {
                    insert_word(codeArr, EXTERNAL_LABEL_CODING, &labelAddressCopy);
                }
                /*If the label is relocatable*/
                else {
                    /*Insert the label's address encoding to the code array*/
                    label_address_to_binary_word(symbol_get_value(currentSymbol), word);
                    insert_word(codeArr, word, &labelAddressCopy);
                }
                found = 1;
            }
            currentSymbol = symbol_get_next(currentSymbol);
        }
        currentLabel = label_get_next(currentLabel);
    }
}

/*Check that every label used throughout the input file defined somewhere else in the file
 using the symbol table, 0 if true, none zero value if false.*/
static int check_labels_table(Label labelsTable, Symbol symbolTable, Extern *externalsTable, char *filename) {
    /*Initialize variables*/
    Label currentLabel = labelsTable;
    Symbol currentSymbol;
    int errorLineNumber = 0;
    int found = 1;
    /*Iterate on the labels list*/
    while ((currentLabel != NULL) && found) {
        currentSymbol = symbolTable;
        found = 0;
        /*Iterate on the symbols list*/
        while((currentSymbol != NULL) && !found){
            /*If the label's name match the symbol's name*/
            if(!strcmp(label_get_name(currentLabel), symbol_get_name(currentSymbol))) {
                /*If it's external label, insert it to the externals table*/
                if(symbol_get_type(currentSymbol) == EXTERNAL) {
                    insert_extern(externalsTable, symbol_get_name(currentSymbol),
                                  label_get_address(currentLabel));
                }
                found = 1;
            }
            currentSymbol = symbol_get_next(currentSymbol);
        }
        /*If the label is not defined*/
        if(!found) {
            errorLineNumber = label_get_lineNumber(currentLabel);
            UNDEFINED_LABEL_USE(filename, errorLineNumber)
        }
        currentLabel = label_get_next(currentLabel);
    }
    /*If at list one of the labels is not in the symbol table*/
    if(!found) {
        return errorLineNumber;
    }
    return DONE;
}

/*Check that every entry in the entries table defined in the symbol table,
 0 if true, none zero value if false.*/
static int check_entries_table(Entry entriesTable, Symbol symbolTable, char *filename) {
    /*Initialize variables*/
    Entry currentEntry = entriesTable;
    Symbol currentSymbol;
    int errorLineNumber = 0;
    int found = 1;
    /*Iterate on the entries list*/
    while ((currentEntry != NULL) && found) {
        currentSymbol = symbolTable;
        found = 0;
        errorLineNumber = entry_get_lineNumber(currentEntry);
        /*Iterate on the symbols list*/
        while((currentSymbol != NULL) && !found){
            /*If the entry's name match the symbol's name*/
            if(!strcmp(entry_get_name(currentEntry), symbol_get_name(currentSymbol))) {
                if (symbol_get_type(currentSymbol) == EXTERNAL) {
                    ERROR_ENTRY_EXTERN(filename, errorLineNumber)
                }
                /*Insert the address of the label definition to the entry node*/
                entry_set_address(currentEntry, symbol_get_value(currentSymbol));
                found = 1;
            }
            currentSymbol = symbol_get_next(currentSymbol);
        }
        /*Print an error if not found the label definition of the entry*/
        if(!found) {
            UNDEFINED_ENTRY_DEFINITION(filename, errorLineNumber)
        }
        currentEntry = entry_get_next(currentEntry);
    }
    /*If at list one of the entries is not in the symbol table*/
    if(!found) {
        return errorLineNumber;
    }
    return DONE;
}

/*Perform the second pass of the assembler on the input file.
 Return 1 if encounter any errors during the second pass, 0 otherwise*/
int second_pass(char *filename, Symbol *symbolTable, Entry *entriesTable,
                Extern *externalsTable, Label *labelsTable, char codeArr[MEMORY_SIZE][WORD_SIZE]) {
    int errorLineNumber; /*For writing error line number*/
    /*Check if all the entries are valid*/
    errorLineNumber = check_entries_table(*entriesTable, *symbolTable, filename);
    if(errorLineNumber) {
        return UNDEFINED_ENTRY;
    }
    /*Check if all label uses are valid*/
    errorLineNumber = check_labels_table(*labelsTable, *symbolTable, externalsTable, filename);
    if(errorLineNumber) {
        return UNDEFINED_LABEL;
    }
    /*Update the labels coding in the code array*/
    update_labels_coding(*labelsTable, *symbolTable, codeArr);

    /*there are no errors in the input file*/
    return VALID_CODE;

}