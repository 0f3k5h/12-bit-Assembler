/*
utilities.c:
Implement functions useful for other files.
*/

#include "utilities.h"

/*Skip the spaces in the start of a string if any*/
char *skip_first_spaces(char *command) {
    int i = 0;
    while (isspace(command[i])) {
        i++;
    }
    return command + i;
}

/*Copy a word into the input words array in the input index*/
void insert_word(char arr[MEMORY_SIZE][WORD_SIZE], const char word[WORD_SIZE], int *wordIndex) {
    int i;
    for (i=0 ; i<WORD_SIZE; i++)
    {
        arr[*wordIndex][i] = word[i];
    }
    (*wordIndex)++;
}

/*Check that the given string don't begin with one of the saved words*/
int is_saved_word(char *str) {
    /*The array of all the saved words*/
    char *commands[] = {"mov","cmp","add","sub","not","clr","lea","inc", \
    "dec","jmp","bne","red","prn","jsr","rts","stop", "data", \
    "string", "entry", "extern", "mcro", "endmcro"};
    int i;
    for (i=0; i<COMMANDS_NUM; i++) {
        int commandLen = (int)(strlen(commands[i]));
        /*If str begin with a saved word*/
        if(!strncmp(str, commands[i], commandLen) && (str[commandLen] || isspace(str[commandLen]))) {
            return TRUE;
        }
    }
    return FALSE;
}

/*Check if the start of str is a legal label,
skip it if it's legal and store the label in the input variable*/
char *skip_label(char *str, char *currentLabel, int isDefinition) {
    /*Initialize variables*/
    int i = 0;
    int labelSize = 0;

    /*Check that the label is not one of the saved words*/
    if(is_saved_word(str)) {
        return ERROR_UNDEF;
    }

    /*Check the first character*/
    if (isalpha(str[i])){
        labelSize++;
        /*Copy the first character*/
        currentLabel[i] = str[i];
        i++;
    }
    else {
        return ERROR_UNDEF;
    }

    /*Check the other characters, run until encounter nor alphabetic
     or digit character or until the maximum label size*/
    while ((isalpha(str[i]) || isdigit(str[i])) && i<LABEL_SIZE)
    {
        labelSize++;
        /*Copy the current character*/
        currentLabel[i] = str[i];
        i++;
    }

    /*Label is too big*/
    if(i >= LABEL_SIZE) {
        return ERROR_UNDEF;
    }

    /*If the function check label definition, ':' is allowed at the end*/
    if (isDefinition) {
        if (str[i] == ':') {
            i++;
        }
        else {
            return ERROR_UNDEF;
        }
    }

    /*Return an error value if exited the loop illegally*/
    else if(str[i] && str[i] != ',' && !isspace(str[i]) ) {
        return ERROR_UNDEF;
    }

    /*The label is legal, add end character to the label's copy*/
    if(isDefinition) {
        currentLabel[i-1] = '\0';
    }
    else {
        currentLabel[i] = '\0';
    }

    return str + i;
}
