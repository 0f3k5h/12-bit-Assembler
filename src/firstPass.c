/*
firstPass.c:
Perform the first pass of the assembler on the input file.
If encounter an error it will print the first error encounter
on each line and move to the next line in the input file.
After the end of the first pass the code and data arrays
should have the encoding of the words required excluding label
words
*/

#include "firstPass.h"

/*Macros*/
#define COMMENT_SIGN ';'
#define INSTRUCTION_SIGN '.'
/*Check if the line is a comment or black line*/
#define IS_COMMENT_OR_BLANK(ch)\
    if (ch == COMMENT_SIGN || !ch) {\
        return LEGAL_COMMAND;\
    }
/*Check if the memory is full*/
#define IS_MEMORY_FULL(flag, filename, lineCount)\
    if (flag == 1 && !get_line(command, input)) {\
        printf("Error at %s line %d: out of memory\n", filename, lineCount);\
        return ERROR;\
    }

/*Read one line from the input file*/
static int get_line(char command[], FILE *input) {

    if (fgets(command, LINE_SIZE, input) == NULL) {
        return ERROR;
    }
    return DONE;
}

/*Handle a line from the input file during the first pass and return whether it's a legal command*/
static int check_line(char *command, int lineCount, char *filename, int *cc, int *dc,
                      Symbol *symbolTable, Entry *entriesTable, Label *labelsTable,
                      char codeArr[MEMORY_SIZE][WORD_SIZE], char dataArr[MEMORY_SIZE][WORD_SIZE], int *memoryFull) {
    /*Initialize variables*/
    int commandName;
    char *currentLabel = (char *)malloc(sizeof(char)*LABEL_SIZE);
    char *currentNumber =  (char *)malloc(sizeof(char)*LINE_SIZE);
    char *LabelDefinition; /*Buffer to check label definition*/
    int isLabelDefinition = FALSE;
    /*The array of all the possible commands and instructions*/
    char *commands[COMMANDS_NUM] = {"mov","cmp","add","sub","not","clr","lea","inc", \
    "dec","jmp","bne","red","prn","jsr","rts","stop", "data", \
    "string", "entry", "extern", "mcro", "endmcro"};

    MEMORY_ALLOCATION_ERROR(currentLabel)
    MEMORY_ALLOCATION_ERROR(currentNumber)

    /*Skip all white characters in the beginning of the command*/
    command = skip_first_spaces(command);

    /*Skip comments and blank lines*/
    IS_COMMENT_OR_BLANK(command[0])

    /*Check if the command start with a definition of a label*/
    LabelDefinition = skip_label(command, currentLabel, TRUE);
    if (LabelDefinition != NULL) {
        /*Turn on the label definition flag*/
        isLabelDefinition = TRUE;
        /*Skip the label definition*/
        command = skip_label(command, currentLabel, TRUE);
        command = skip_first_spaces(command);
    }

    /*Skip line with empty label definition*/
    IS_COMMENT_OR_BLANK(command[0])

    /*Handle the line if it's an instruction*/
    if (command[0] == INSTRUCTION_SIGN) {
        command++;
        return check_instruction(command, commands, cc, dc, lineCount, filename, isLabelDefinition,
                                 dataArr, currentLabel, symbolTable, entriesTable, memoryFull);
    }
    /* If existed, insert the label definition to the symbol table*/
    if(isLabelDefinition) {
        insert_symbol(symbolTable, currentLabel, *cc,
                      RELOCATABLE, CODE_SECTION,filename, lineCount);
    }

    /*Get the index of the command in the commands array*/
    commandName = get_command_name(command, commands);

    /*Handle the line if it's a command*/
    return check_command(command, commandName, commands, cc, dc,
                         codeArr, memoryFull, lineCount, filename, labelsTable);
}

/*Read every line from the input file and perform the first pass of the assembler,
 Return whether there were any errors during the first pass of the assembler */
int first_pass(FILE *input, char *filename, int *cc, int *dc, Symbol *symbolTable,
               Entry *entriesTable, Label *labelsTable,
               char codeArr[MEMORY_SIZE][WORD_SIZE], char dataArr[MEMORY_SIZE][WORD_SIZE]) {
    /*Initialize variables*/
    char command[LINE_SIZE]; /*The current command checked*/
    int lineCount = 0; /*Line number*/
    int isSyntaxOk = 0; /*Return value*/
    int memoryFull = 0; /*Flag for out of memory error*/

    /*Read every line from the input file*/
    while (!get_line(command, input) && !memoryFull) {
        lineCount++;
        /*Handle the line, mark syntax errors if any*/
        if (check_line(command, lineCount, filename, cc, dc, symbolTable, entriesTable,
                       labelsTable, codeArr, dataArr, &memoryFull)) {
            isSyntaxOk = 1;
        }
    }
    /*Check if the memory is full*/
    IS_MEMORY_FULL(memoryFull, filename, lineCount)

    /*Update the symbol table according to the code section size*/
    update_symbol_table(symbolTable, (*cc)-MEMORY_BASE_ADDRESS);

    return isSyntaxOk;
}