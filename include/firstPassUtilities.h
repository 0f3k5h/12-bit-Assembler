#ifndef FIRST_PASS_UTILITIES_H
#define FIRST_PASS_UTILITIES_H

#include "utilities.h"

/*Check for missing comma between operands*/
#define MISS_COMMA(ch, lineCount, filename)\
    if (ch != ',') {\
        printf("Error at %s line %d: Missing comma\n", filename, lineCount);\
        return ILLEGAL_COMMAND;\
    }
/*Check for missing parameter*/
#define MISS_PARAM(ch, lineCount, filename)\
    if (!ch) {\
        printf("Error at %s line %d: Missing parameter\n", filename, lineCount);\
        return ILLEGAL_COMMAND;\
    }
/*Print error for illegal operand*/
#define INVALID_OPERAND(lineCount, filename)\
    printf("Error at %s line %d: Invalid operand\n", filename, lineCount);\
    return ILLEGAL_COMMAND;
/*Check for out of memory error*/
#define CHECK_MEMORY_SPACE(size)\
    if ((*cc + *dc) > size) { \
        *memoryFull = 1;\
        return ILLEGAL_COMMAND;\
    }

/*Enum to simplify the command name comparisons*/
enum commandNames {
    MOV,CMP,ADD,SUB,NOT,CLR,LEA,INC,DEC,JMP,BNE,RED,PRN,JSR,RTS,STOP,DATA,STRING,ENTRY,EXTERN
};

/*Get registry index and return its binary representation
 in the format needed for the code array*/
char *reg_index_to_binary(int regIndex);
/*Insert the source and destination registries coding into word*/
void coding_reg_index(char word[WORD_SIZE], const char *source, const char *destination);
/*Insert to word the binary representation of a decimal number.
 Uses two's complement method to convert negative numbers*/
void decimal_to_binary_word(int decimal, char word[WORD_SIZE]);
/*Insert the addressing of a first word to word according to the
 operands addressing and opcode*/
void add_operands_addressing(char word[WORD_SIZE], int source, int destination, int opcode);
/*Shift binary word two bits to the left*/
void shift_word_two_Left(char *word);
/*Check if the start of str is a legal number,
 skip it if it's legal and return the number*/
char *skip_num(char *str, char *num, int section);
/*Check if the start of str is a legal register,
skip it if it's legal and keep the register's index*/
char *skip_register(char *str, int *regIndex);

#endif /*FIRST_PASS_UTILITIES_H*/
