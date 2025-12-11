#ifndef UTILITIES_H
#define UTILITIES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/*Macros*/
#define LINE_SIZE 82 /*Including '\n' and '\0' characters*/
#define WORD_SIZE 12
#define MEMORY_SIZE 1024
#define A_R_E_LSB 11
#define A_R_E_MSB 10
#define TRUE 1
#define FALSE 0
#define ERROR 1
#define DONE 0
#define DATA_SECTION 2
#define CODE_SECTION 1
#define COMMANDS_NUM 22
#define EXTERNAL 2
#define RELOCATABLE 1
#define LABEL_SIZE 31
#define ERROR_UNDEF NULL
/*Check for memory allocation error*/
#define MEMORY_ALLOCATION_ERROR(pointer) \
    if(pointer == NULL) { \
        printf("Memory allocation failed.\n");\
        exit(ERROR);\
    }
/*Check for extra test error*/
#define EXTRA_TEXT(ch, lineCount, filename)\
    command = skip_first_spaces(command);\
    if (ch) {\
        printf("Error at %s line %d: Extraneous text after end of command\n", filename, lineCount);\
        return 1;\
    }

/*Skip the spaces in the start of a string if any*/
char *skip_first_spaces(char *command);
/*Copy a word into the input words array in the input index*/
void insert_word(char arr[MEMORY_SIZE][WORD_SIZE], const char word[WORD_SIZE], int *wordIndex);
/*Check that the given string don't begin with one of the saved words*/
int is_saved_word(char *str);
/*Check if the start of str is a legal label,
skip it if it's legal and store the label in the input variable*/
char *skip_label(char *str, char *currentLabel, int isDefinition);

#endif /*UTILITIES_H*/
