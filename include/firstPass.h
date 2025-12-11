#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include <ctype.h>
#include "utilities.h"
#include "structures.h"
#include "instructionsHandling.h"
#include "commandsHandling.h"

/*Macros*/
#define LEGAL_COMMAND 0
#define ILLEGAL_COMMAND 1
#define LABEL_WORD '?'
#define MEMORY_BASE_ADDRESS 100
#define MEMORY_SIZE 1024

/*Read every line from the input file and perform the first pass of the assembler,
 Return whether there were any errors during the first pass of the assembler */
int first_pass(FILE *input, char *filename, int *cc, int *dc, Symbol *symbolTable,
               Entry *entriesTable, Label *labelsTable, char codeArr[MEMORY_SIZE][WORD_SIZE],
               char dataArr[MEMORY_SIZE][WORD_SIZE]);

#endif /*FIRST_PASS_H*/