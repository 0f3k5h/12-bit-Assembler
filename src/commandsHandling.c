/*
commandsHandling.c:
Handle command type line.
*/

#include "firstPass.h"

/*Macros*/
#define OPCODES_NUM 16
#define COMMAND_NOT_FOUND (-1)
#define UNDEFINED_OPERAND 0
#define EMPTY 0
#define NUMBER 1
#define LABEL 3
#define REGISTER 5
/*Check if the command name is undefined*/
#define UNDEF_COMMAND(commandName, lineCount, filename)\
    if (commandName == COMMAND_NOT_FOUND) {\
        printf("Error at %s line %d: Undefined command name\n", filename, lineCount);\
        return ILLEGAL_COMMAND;\
    }
/*Check for multiple commas*/
#define MUL_COMMA(ch, lineCount, filename)\
    if (ch == ',') {\
        printf("Error at %s line %d: Multiple consecutive commas\n", filename, lineCount);\
        return ILLEGAL_COMMAND;\
    }
/*Insert a sign represented a future label word to the code array*/
#define INSERT_LABEL_WORD(index)\
    word[0] = LABEL_WORD;\
    insert_label(labelsTable, currentLabel, *index, lineCount);\
    insert_word(codeArr, word, index);
/*Insert the first word of the command to the code array*/
#define INSERT_FIRST_WORD(src, dest)\
    add_operands_addressing(word, src, dest, commandName);\
    insert_word(codeArr, word, cc);
/*Insert a number word to the code array*/
#define INSERT_NUMBER_WORD(index)\
    decimal_to_binary_word(atoi(currentNumber), word);\
    shift_word_two_Left(word);\
    insert_word(codeArr, word, index);
/*Insert a register word to the code array*/
#define INSERT_REGISTER_WORD(src, dest)\
    coding_reg_index(word, reg_index_to_binary(src), reg_index_to_binary(dest));\
    insert_word(codeArr, word, cc);
/*Check for errors between two operands in double operands commands*/
#define CHECK_ERRORS_BETWEEN_OPERANDS()\
    command = skip_first_spaces(command);\
    MISS_COMMA(command[0], lineCount, filename)\
    command++;\
    command = skip_first_spaces(command);\
    MUL_COMMA(command[0], lineCount, filename)\
    MISS_PARAM(command[0], lineCount, filename)\

/*This function return the index of the given command at the commands array*/
int get_command_name(char *command, char *commands[]) {
    int i;
    int chars = 0;

    /*Calculate the length of the command*/
    for (i = 0; command[i] && !isspace(command[i]) && command[i] != ','; i++) {
        chars++;
    }

    /*For every command in the commands array*/
    for (i = 0; i < OPCODES_NUM; i++) {

        /*Check if the command is equal to the current command in the array*/
        if (strlen(commands[i]) == chars && !strncmp(commands[i], command, chars)) {
            return i;
        }
    }

    /*The command given is not valid*/
    return COMMAND_NOT_FOUND;
}

/*Return the operand type*/
static int which_operand(char *str) {
    /*Allocate memory space for the copy of the command*/
    char *command_copy = (char *) malloc(sizeof(char)*LINE_SIZE);
    /*Will not be used, but necessary for the below functions calls*/
    int regIndex;
    char *number = (char *) malloc(sizeof(char)*LINE_SIZE);
    char *label = (char *) malloc(sizeof(char)*LABEL_SIZE);
    MEMORY_ALLOCATION_ERROR(number)
    MEMORY_ALLOCATION_ERROR(command_copy)

    /*Copy the command*/
    strcpy(command_copy, str);

    /*Check if the operand is number*/
    if(skip_num(command_copy, number, CODE_SECTION) != NULL) {
        free(command_copy);
        free(number);
        free(label);
        return NUMBER;
    }
    /*Check if the operand is label*/
    if(skip_label(command_copy, label, FALSE) != NULL) {
        free(command_copy);
        free(number);
        free(label);
        return LABEL;
    }
    /*Check if the operand is register*/
    if(skip_register(command_copy, &regIndex) != NULL) {
        free(command_copy);
        free(number);
        free(label);
        return REGISTER;
    }
    /*If the operand is none of the above*/
    return UNDEFINED_OPERAND;
}

/*Handle with commands of two operands*/
static int check_double_operands_command(char *command, int commandName, int *cc, const int *dc,
                                         char word[WORD_SIZE], char codeArr[MEMORY_SIZE][WORD_SIZE],
                                         int lineCount, char *filename, Label *labelsTable,
                                         char *currentLabel, char *currentNumber,
                                         int *memoryFull, int *ccCopy) {
    /*Initialize variables*/
    int firstOperand = EMPTY;
    int sourceRegIndex = EMPTY;
    int destinationRegIndex = EMPTY;

    /*Check the first operand*/
    if(which_operand(command) == LABEL){
        /*Check that there is enough space in memory for 3 words*/
        CHECK_MEMORY_SPACE(MEMORY_SIZE-2)
        /*Check if the label name is valid*/
        command = skip_label(command, currentLabel, FALSE);
        firstOperand = LABEL;
        *ccCopy = *cc+1;
        /*Keep a word for the label*/
        INSERT_LABEL_WORD(ccCopy)
        free(ccCopy);
    }
    else {

        /*The operand need to be a label*/
        if (commandName == LEA){
            INVALID_OPERAND(lineCount, filename)
        }

            /*The operand can be a label, register or number*/
        else {
            if (which_operand(command) == REGISTER){
                /*Check if the register name is valid*/
                command = skip_register(command, &sourceRegIndex);
                firstOperand = REGISTER;
            }
            else if (which_operand(command) == NUMBER){
                /*Check that there is enough space in memory for 3 words*/
                CHECK_MEMORY_SPACE(MEMORY_SIZE-2)
                /*Check if the number is valid*/
                command = skip_num(command, currentNumber, CODE_SECTION);
                firstOperand = NUMBER;
                *ccCopy = *cc+1;
                INSERT_NUMBER_WORD(ccCopy)
                free(ccCopy);
            }
            else {
                INVALID_OPERAND(lineCount, filename)
            }
        }
    }

    CHECK_ERRORS_BETWEEN_OPERANDS()

    /*Check the second operand*/
    if (which_operand(command) == LABEL){
        command = skip_label(command, currentLabel, FALSE);
        /*Add the encoding of the first word to the code array*/
        INSERT_FIRST_WORD(firstOperand, LABEL)
        /*If the first operand is register*/
        if(firstOperand == REGISTER) {
            /*Check that there is enough space in memory for 3 words*/
            CHECK_MEMORY_SPACE(MEMORY_SIZE-2)
            /*Add the encoding of the second word to the code array*/
            INSERT_REGISTER_WORD(sourceRegIndex, EMPTY)
        }
        else {
            (*cc)++;
        }
        /*Keep a word for the label*/
        INSERT_LABEL_WORD(cc)
        free(currentLabel);

    }
    else if (which_operand(command) == REGISTER) {
        /*Check if the register name is valid*/
        command = skip_register(command, &destinationRegIndex);
        /*Add the encoding of the command to the code array*/
        INSERT_FIRST_WORD(firstOperand, REGISTER)
        if(firstOperand == REGISTER) {
            /*Add the encoding of the second word to the code array*/
            INSERT_REGISTER_WORD(sourceRegIndex, destinationRegIndex)
        }
        else {
            (*cc)++;
            /*Add the encoding of the second word to the code array*/
            INSERT_REGISTER_WORD(EMPTY, destinationRegIndex)
        }
    }
    else if (commandName == CMP) {
        /*Check if the number is valid*/
        if (which_operand(command) == NUMBER){
            command = skip_num(command, currentNumber, CODE_SECTION);
            /*Add the encoding of the command to the code array*/
            INSERT_FIRST_WORD(firstOperand, NUMBER)
            if(firstOperand == REGISTER) {
                /*Check that there is enough space in memory for 3 words*/
                CHECK_MEMORY_SPACE(MEMORY_SIZE-2)
                /*Add the encoding of the second word to the code array*/
                INSERT_REGISTER_WORD(sourceRegIndex, EMPTY)
            }
            else {
                (*cc)++;
            }
            INSERT_NUMBER_WORD(cc)
            free(currentNumber);
        }
        else {
            INVALID_OPERAND(lineCount, filename)
        }
    }
    else {
        INVALID_OPERAND(lineCount, filename)
    }

    /*Check for extra characters in the end of the line*/
    EXTRA_TEXT(command[0], lineCount, filename)

    return LEGAL_COMMAND;
}

/*Handle with commands of one operand*/
static int check_single_operand_command(char *command, int commandName, int *cc, char *currentLabel,
                                        char *currentNumber, char word[WORD_SIZE],
                                        char codeArr[MEMORY_SIZE][WORD_SIZE], int lineCount,
                                        char *filename, Label *labelsTable) {
    /*Initialize variables*/
    int destinationRegIndex = EMPTY;

    if (commandName == PRN) {
        /*The operand can be a label, register or number*/
        if (which_operand(command) == LABEL){
            /*Check if the label name is valid*/
            command = skip_label(command, currentLabel, FALSE);
            /*Add the encoding of the first word to the code array*/
            INSERT_FIRST_WORD(EMPTY, LABEL)
            /*Keep a word for the label*/
            INSERT_LABEL_WORD(cc)
        }
        else if (which_operand(command) == REGISTER){
            /*Check if the register name is valid*/
            command = skip_register(command, &destinationRegIndex);
            /*Add the encoding of the command to the code array*/
            INSERT_FIRST_WORD(EMPTY, REGISTER)
            INSERT_REGISTER_WORD(EMPTY, destinationRegIndex)
        }
        else if (which_operand(command) == NUMBER){
            /*Check if the number is valid*/
            command = skip_num(command, currentNumber, CODE_SECTION);
            /*Add the encoding of the command to the code array*/
            INSERT_FIRST_WORD(EMPTY, NUMBER)
            /*Insert a word represented the number operand*/
            INSERT_NUMBER_WORD(cc)
            free(currentNumber);
        }
        else {
            INVALID_OPERAND(lineCount, filename)
        }
        /*Check for extra characters in the end of the line*/
        EXTRA_TEXT(command[0], lineCount, filename)
        return LEGAL_COMMAND;
    }

    /*The command is not prn if got to here,
    The operand can be a label or register*/

    if (which_operand(command) == LABEL){
        /*Skip and keep the label*/
        command = skip_label(command, currentLabel, FALSE);
        /*Add the encoding of the first word to the code array*/
        INSERT_FIRST_WORD(EMPTY, LABEL)
        /*Keep a word for the label*/
        INSERT_LABEL_WORD(cc)
        free(currentLabel);
    }
    else if (which_operand(command) == REGISTER){
        /*Check if the register name is valid*/
        command = skip_register(command, &destinationRegIndex);
        /*Add the encoding of the first word to the code array*/
        INSERT_FIRST_WORD(EMPTY, REGISTER)
        /*Add the encoding of the second word to the code array*/
        INSERT_REGISTER_WORD(EMPTY, destinationRegIndex)

    }
    else {
        INVALID_OPERAND(lineCount, filename)
    }
    /*Check for extra characters in the end of the line*/
    EXTRA_TEXT(command[0], lineCount, filename)
    return LEGAL_COMMAND;
}

/*Handle with commands of no operands*/
static int check_no_operands_command(char *command, int commandName, int *cc, const int *dc,
                                     int *memoryFull, int lineCount, char *filename,
                                     char word[WORD_SIZE], char codeArr[MEMORY_SIZE][WORD_SIZE]) {
    /*Check that there is enough space in memory for 1 word*/
    CHECK_MEMORY_SPACE(MEMORY_SIZE)
    /*Check for extra characters in the end of the line*/
    EXTRA_TEXT(command[0], lineCount, filename)
    /*Insert the first and only word of the command to the code array*/
    INSERT_FIRST_WORD(EMPTY, EMPTY)
    /*Mark that got stop command*/
    return LEGAL_COMMAND;
}

/*Handle with a command type line from the current input file*/
int check_command(char *command, int commandName, char *commands[COMMANDS_NUM], int *cc, int *dc,
                  char codeArr[MEMORY_SIZE][WORD_SIZE], int *memoryFull, int lineCount,
                  char *filename, Label *labelsTable) {
    /*Initialize variables*/
    char word[WORD_SIZE]; /*Word variable to insert to the code array*/
    int *ccCopy = (int *)malloc(sizeof(int));
    char *currentLabel = (char *)malloc(sizeof(char)*LABEL_SIZE);
    char *currentNumber =  (char *)malloc(sizeof(char)*LINE_SIZE);

    /*Check if the commands is not defined*/
    UNDEF_COMMAND(commandName, lineCount, filename)

    /*Skip the command name in the full command line*/
    command += strlen(commands[commandName]);

    /*If the command should not get any operands*/
    if (commandName == RTS || commandName == STOP) {
        return check_no_operands_command(command, commandName, cc, dc, memoryFull, lineCount, filename, word, codeArr);
    }
    /*Remove white characters between the command name and the first operand*/
    command = skip_first_spaces(command);

    /*The command should get at list one operand if we got to here,
    so we check if the operand is missing*/
    MISS_PARAM(command[0], lineCount, filename)

    /*The command should get at least one operand if got to here*/

    /*Check that there is enough space in memory for 2 words*/
    CHECK_MEMORY_SPACE(MEMORY_SIZE-1)

    /*If the command should get exactly one operand*/
    if (commandName == NOT || commandName == CLR || commandName == INC ||
        commandName == DEC || commandName == JMP || commandName == BNE ||
        commandName == RED || commandName == JSR || commandName == PRN) {

        return check_single_operand_command(command, commandName, cc, currentLabel,
                                            currentNumber, word, codeArr, lineCount,
                                            filename, labelsTable);
    }

    /*The command should get two operands if got to here*/
    return check_double_operands_command(command, commandName, cc, dc, word, codeArr,
                                         lineCount, filename, labelsTable, currentLabel,
                                         currentNumber, memoryFull, ccCopy);

}
