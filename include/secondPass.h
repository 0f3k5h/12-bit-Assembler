#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include "structures.h"

/*Perform the second pass of the assembler on the input file.
 Return 1 if encounter any errors during the second pass, 0 otherwise*/
int second_pass(char *filename, Symbol *symbolTable, Entry *entriesTable, Extern *externalsTable,
                Label *labelsTable, char codeArr[MEMORY_SIZE][WORD_SIZE]);

#endif /*SECOND_PASS_H*/