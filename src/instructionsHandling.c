/*
instructionsHandling.c:
Handle instruction type line.
*/

#include "instructionsHandling.h"

/*Macros*/
#define UNKNOWN_VALUE (-1)
#define NULL_CHAR_ASCII 0
/*Print error for undefined instruction*/
#define UNDEF_INSTRUC(filename, lineCount)\
    printf("Error at %s line %d: Undefined instruction name\n", filename, lineCount);\
    return ILLEGAL_COMMAND;

/*Check if the command is a legal data instruction */
static int check_data(char *command, int lineCount, char *filename, int *dc, const int *cc,
                      char dataArr[MEMORY_SIZE][WORD_SIZE], int *memoryFull) {
    /*A char array to write every number to the data array*/
    char word[WORD_SIZE];

    char *currentNumber = (char *)malloc(sizeof(char)*LINE_SIZE);
    MEMORY_ALLOCATION_ERROR(currentNumber)

    /*Check for missing parameter*/
    command = skip_first_spaces(command);
    MISS_PARAM(command[0], lineCount, filename)

    /*Check validity of the first number*/
    command = skip_num(command, currentNumber, DATA_SECTION);
    if (command == NULL) {
        INVALID_OPERAND(lineCount, filename)
    }
    /*Check that there is enough space in memory for 1 word*/
    CHECK_MEMORY_SPACE(MEMORY_SIZE)
    /*Insert the first number to the data array*/
    decimal_to_binary_word(atoi(currentNumber), word);
    insert_word(dataArr, word, dc);

    /*Check the syntax of the numbers in the data instruction
     and insert every number to the data array*/
    while (command[0]) {
        /*Skip white characters before a comma*/
        command = skip_first_spaces(command);
        if (command[0] == ',') {
            command++;
            /*Check for missing parameter after a comma*/
            command = skip_first_spaces(command);
            MISS_PARAM(command[0], lineCount, filename)
            /*Check the validity of the current number*/
            command = skip_num(command, currentNumber, DATA_SECTION);
            if (command == NULL) {
                INVALID_OPERAND(lineCount, filename)
            }
            /*Check that there is enough space in memory for 1 word*/
            CHECK_MEMORY_SPACE(MEMORY_SIZE)
            /*Insert the current number to the data array*/
            decimal_to_binary_word(atoi(currentNumber), word);
            insert_word(dataArr, word, dc);
        }
        else {
            /*If missing comma between two numbers*/
            if (command[0]) {
                MISS_COMMA(command[0], lineCount, filename)
            }
        }
    }

    free(currentNumber);
    return LEGAL_COMMAND;
}

/*Check if the command is a legal string instruction */
static int check_string(char *command, int lineCount, char *filename, int *dc, const int *cc,
                        char dataArr[MEMORY_SIZE][WORD_SIZE], int *memoryFull) {
    /*A char array to write every char to the data array*/
    char word[WORD_SIZE];

    /*Check for missing parameter*/
    command = skip_first_spaces(command);
    MISS_PARAM(command[0], lineCount, filename)

    /*Check for opening double quotation sign*/
    if (command[0] == '"') {
        command++;
        /*Run until the end of the string*/
        while (command[0] != '"' && command[0]) {
            /*Check that there is enough space in memory for 1 word*/
            CHECK_MEMORY_SPACE(MEMORY_SIZE)
            /*insert the current character to the data array*/
            decimal_to_binary_word(command[0], word);
            insert_word(dataArr, word, dc);
            command++;
        }
        /*If exited the while loop in the legal way*/
        if (command[0] == '"') {
            command++;
            /*Check that there is enough space in memory for 1 word*/
            CHECK_MEMORY_SPACE(MEMORY_SIZE)
            /*Insert null character to the data array for mark end of string*/
            decimal_to_binary_word(NULL_CHAR_ASCII, word);
            insert_word(dataArr, word, dc);
            command = skip_first_spaces(command);
            /*Check for extra characters in the end of the line*/
            EXTRA_TEXT(command[0], lineCount, filename)
            return LEGAL_COMMAND;
        }
    }
    /*Misses double quotation sign*/
    printf("Error at %s line %d: Missing double quotation sign\n", filename, lineCount);
    return ILLEGAL_COMMAND;
}

/*Check if the command is a legal extern instruction*/
static int check_extern(char *command, int lineCount, char *filename, Symbol *symbolTable) {
    /*Allocate memory*/
    char *labelBuffer = (char *)malloc(sizeof(char)*LABEL_SIZE);
    MEMORY_ALLOCATION_ERROR(labelBuffer)
    /*Check for missing parameter*/
    command = skip_first_spaces(command);
    MISS_PARAM(command[0], lineCount, filename)
    /*Check and store the label*/
    command = skip_label(command, labelBuffer, FALSE);
    /*If the label is legal*/
    if (command != NULL) {
        /*Insert the label to the symbol table with unknown value*/
        insert_symbol(symbolTable, labelBuffer, UNKNOWN_VALUE,
                      EXTERNAL, CODE_SECTION, filename, lineCount);
    }
    /*If the label is illegal*/
    else {
        INVALID_OPERAND(lineCount, filename)
    }
    /*Check for extra text in the end of the line*/
    command = skip_first_spaces(command);
    EXTRA_TEXT(command[0], lineCount, filename)

    free(labelBuffer);
    return LEGAL_COMMAND;
}

/*Check if the command is a legal entry instruction */
static int check_entry(char *command, int lineCount, char *filename, Entry *entriesTable) {
    /*Allocate memory*/
    char *labelBuffer = (char *)malloc(sizeof(char)*LABEL_SIZE);
    MEMORY_ALLOCATION_ERROR(labelBuffer)
    /*Check for missing parameter*/
    command = skip_first_spaces(command);
    MISS_PARAM(command[0], lineCount, filename)
    /*Check and store the label*/
    command = skip_label(command, labelBuffer, FALSE);
    /*If the label is legal*/
    if (command != NULL) {
        /*Insert the label to the entries table*/
        insert_entry(entriesTable, labelBuffer, filename, lineCount);
    }
    /*If the label is illegal*/
    else {
        INVALID_OPERAND(lineCount, filename)
    }

    /*Check for extra text in the end of the line*/
    command = skip_first_spaces(command);
    EXTRA_TEXT(command[0], lineCount, filename)

    free(labelBuffer);
    return LEGAL_COMMAND;
}

/*Handle instruction type line.
 Return whether it's legal or not*/
int check_instruction(char *command, char *commands[COMMANDS_NUM], int *cc, int *dc,
                      int lineCount, char *filename, int isLabelDefinition,
                      char dataArr[MEMORY_SIZE][WORD_SIZE], char *currentLabel,
                      Symbol *symbolTable, Entry *entriesTable, int *memoryFull) {
    int dcCopy;
    /*If it's a data instruction*/
    if (!strncmp(command, commands[DATA], strlen(commands[DATA]))) {
        dcCopy = *dc;
        /*Handle the data instruction*/
        if (!check_data(command + strlen(commands[DATA]), lineCount,
                        filename, dc, cc, dataArr, memoryFull)) {
            /*If label definition exist, insert the label to the symbol table*/
            if (isLabelDefinition) {
                insert_symbol(symbolTable, currentLabel, dcCopy,
                              RELOCATABLE, DATA_SECTION, filename, lineCount);
            }
            return LEGAL_COMMAND;
        }
        /*Illegal data instruction*/
        return ILLEGAL_COMMAND;
    }
    /*If it's a string instruction*/
    if (!strncmp(command, commands[STRING], strlen(commands[STRING]))) {
        dcCopy = *dc;
        /*Handle the string instruction*/
        if (!check_string(command + strlen(commands[STRING]), lineCount,
                          filename, dc, cc, dataArr, memoryFull)) {
            /*If label definition exist, insert the label to the symbol table*/
            if (isLabelDefinition) {
                insert_symbol(symbolTable, currentLabel, dcCopy,
                              RELOCATABLE, DATA_SECTION,filename, lineCount);
            }
            return LEGAL_COMMAND;
        }
        /*Illegal string instruction*/
        return ILLEGAL_COMMAND;
    }
    /*If it's an extern instruction*/
    if (!strncmp(command, commands[EXTERN], strlen(commands[EXTERN]))) {
        /*Handle the extern instruction*/
        if (!check_extern(command + strlen(commands[EXTERN]),
                          lineCount, filename, symbolTable)) {
            return LEGAL_COMMAND;
        }
        /*Illegal extern instruction*/
        return ILLEGAL_COMMAND;
    }
    /*If it's an entry instruction*/
    if (!strncmp(command, commands[ENTRY], strlen(commands[ENTRY]))) {
        /*Handle the entry instruction*/
        if (!check_entry(command + strlen(commands[ENTRY]),
                         lineCount, filename, entriesTable)) {
            return LEGAL_COMMAND;
        }
        /*Illegal entry instruction*/
        return ILLEGAL_COMMAND;
    }
    /*If the instruction name is undefined*/
    UNDEF_INSTRUC(filename, lineCount)
}
