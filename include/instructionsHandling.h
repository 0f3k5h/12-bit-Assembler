#ifndef INSTRUCTIONS_HANDLING_H
#define INSTRUCTIONS_HANDLING_H

#include "firstPass.h"
#include "firstPassUtilities.h"

/*Handle instruction type line.
 Return whether it's legal or not*/
int check_instruction(char *command, char *commands[COMMANDS_NUM], int *cc, int *dc, int lineCount,
                      char *filename, int isLabelDefinition, char dataArr[MEMORY_SIZE][WORD_SIZE],
                      char *currentLabel, Symbol *symbolTable, Entry *entriesTable, int *memoryFull);

#endif /*INSTRUCTIONS_HANDLING_H*/
