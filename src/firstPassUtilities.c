/*
firstPassUtilities.c:
Utility functions for the first pass files.
*/

#include "firstPassUtilities.h"

/*Macros*/
#define DATA_NUM_MAX_SIZE 2047
#define DATA_NUM_MIN_SIZE (-2048)
#define CODE_NUM_MAX_SIZE 511
#define CODE_NUM_MIN_SIZE (-512)
#define SMALLEST_REG_INDEX '0'
#define BIGGEST_REG_INDEX '7'
#define OPCODE_SIZE 4
#define ADDRESSING_SIZE 3
#define SOURCE_ADDRESSING_LSB 2
#define DESTINATION_ADDRESSING_LSB 9
#define OPCODE_LSB 6
#define REGISTER_INDEX_LSB 4
#define SOURCE_REG_MSB 0
#define DESTINATION_REG_LSB 9
#define DESTINATION_REG_MSB 5
/*Add A,R,E bits represented Absolute word*/
#define ADD_ABSOLUTE_A_R_E_BITS(word)\
    word[A_R_E_LSB] = '0';\
    word[A_R_E_MSB] = '0';

/*Get registry index and return its binary representation
 in the format needed for the code array*/
char *reg_index_to_binary(int regIndex) {
    switch(regIndex) {
        case 0:
            return "00000";
        case 1:
            return "00001";
        case 2:
            return "00010";
        case 3:
            return "00011";
        case 4:
            return "00100";
        case 5:
            return "00101";
        case 6:
            return "00110";
        case 7:
            return "00111";
        default:
            return "";
    }
}

/*Insert the source and destination registries coding into word*/
void coding_reg_index(char word[WORD_SIZE], const char *source, const char *destination) {
    /*Initialize indexes*/
    int i;
    int j = REGISTER_INDEX_LSB;
    int k = REGISTER_INDEX_LSB;
    /*Insert the A,R,E bits*/
    ADD_ABSOLUTE_A_R_E_BITS(word)
    /*Insert the destination registry index*/
    for (i = DESTINATION_REG_LSB; i >= DESTINATION_REG_MSB; i--) {
        word[i] = destination[j--];
    }
    /*Insert the source registry index*/
    for (; i >= SOURCE_REG_MSB; i--) {
        word[i] = source[k--];
    }
}

/*Insert to word the binary representation of a decimal number.
 Uses two's complement method to convert negative numbers*/
void decimal_to_binary_word(int decimal, char word[WORD_SIZE]) {
    int i;
    for (i = WORD_SIZE - 1; i >= 0; i--) {
        word[i] = (char)((decimal & 1) + '0');
        decimal >>= 1;
    }
}

/*Insert the addressing of a first word to word according to the
 operands addressing and opcode*/
void add_operands_addressing(char word[WORD_SIZE], int source, int destination, int opcode) {
    /*Insert the addressing of the source operand*/
    int i;
    for (i = 0; i < ADDRESSING_SIZE; i++) {
        word[SOURCE_ADDRESSING_LSB - i] = (source & 1) ? '1' : '0';
        source >>= 1;
    }
    /*Insert the addressing of the destination operand*/
    for (i = 0; i < ADDRESSING_SIZE; i++) {
        word[DESTINATION_ADDRESSING_LSB - i] = (destination & 1) ? '1' : '0';
        destination >>= 1;
    }
    /*Insert the addressing of the opcode*/
    for (i = 0; i < OPCODE_SIZE; i++) {
        word[OPCODE_LSB - i] = (opcode & 1) ? '1' : '0';
        opcode >>= 1;
    }
    /*Insert the A,R,E bits*/
    ADD_ABSOLUTE_A_R_E_BITS(word)
}

/*Shift binary word two bits to the left*/
void shift_word_two_Left(char *word) {
    int i;
    for(i = 0; i<WORD_SIZE-2; i++) {
        word[i] = word[i+2];
    }
    /*Add A,R,E bits*/
    ADD_ABSOLUTE_A_R_E_BITS(word)
}

/*Check if the start of str is a legal number,
 skip it if it's legal and return the number*/
char *skip_num(char *str, char *num, int section) {
    /*Initialize variables*/
    int i=0;
    int decimal;

    /*Check the legality of the beginning of the number*/
    if (((str[i] == '-' || str[i] == '+') && isdigit(str[i+1])) ||
        isdigit(str[i])) {
        /*Keep the first character of the number*/
        num[i] = str[i];
        i++;
    }
    else {
        /*Not a valid number*/
        return ERROR_UNDEF;
    }

    /*Check the next characters*/
    while (isdigit(str[i]))
    {
        /*Keep the current character of the number*/
        num[i] = str[i];
        i++;
    }
    /*If the character after the valid number is not a valid character*/
    if(str[i] && str[i] != ',' && !isspace(str[i])) {
        return ERROR_UNDEF;
    }
    /*Add null character at the end of the number's copy*/
    num[i] = '\0';

    /*Check that the number is in the legal range*/
    decimal = atoi(num);
    /*If the number will be coded to the data section*/
    if (section == DATA_SECTION) {
        if (decimal > DATA_NUM_MAX_SIZE || decimal < DATA_NUM_MIN_SIZE) {
            return ERROR_UNDEF;
        }
    }
    /*If the number will be coded to the code section*/
    if (section == CODE_SECTION) {
        if (decimal > CODE_NUM_MAX_SIZE || decimal < CODE_NUM_MIN_SIZE) {
            return ERROR_UNDEF;
        }
    }
    /*Return the str without the number in the beginning*/
    return str + i;
}

/*Check if the start of str is a legal register,
skip it if it's legal and keep the register's index*/
char *skip_register(char *str, int *regIndex) {
    int i = 0;

    /*Check the first character*/
    if (str[i] == '@'){
        i++;
    }
    else {
        return ERROR_UNDEF;
    }

    /*Check the second character*/
    if (str[i] == 'r'){
        i++;
    }
    else {
        return ERROR_UNDEF;
    }

    /*Check the third character*/
    if ((str[i] < SMALLEST_REG_INDEX ) || (str[i]) > BIGGEST_REG_INDEX) {
        return ERROR_UNDEF;
    }

    /*Keep the register index*/
    *regIndex = str[i] - '0';
    i++;

    /*Return str without the register in the beginning*/
    return str + i;
}


