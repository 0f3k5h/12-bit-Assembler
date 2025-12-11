/*
preAssembler.c:
Write to the .am file the content of the .as (input) file,
including deployment of the macros.
*/

#include "preAssembler.h"

/*Macros*/
#define MCRO 4
#define ENDMCRO 7
/*Check if the macro is a saved word*/
#define IS_MACRO_SAVED_WORD(macro, lineCount, filename)\
    if(is_saved_word(macro)) {\
        printf("Error at %s line %d: Macro cannot be a saved word\n", filename, lineCount);\
        macroErrors = 1;\
        continue;\
    }
/*Check for iilegal macro name*/
#define ILLEGAL_MACRO_NAME(command)\
    if(command == NULL) {\
        printf("Error at %s line %d: Illegal Macro Name\n", filename, lineCount);\
        macroErrors = 1;\
        continue;\
    }
/*Check if the line is greater or equal to the maximum line size
 and the last character is not '\n'*/
#define VALIDATE_LINE_SIZE(line, lineCount, filename) \
    if (strlen(line) >= LINE_SIZE-1 && line[LINE_SIZE-2] != '\n') {\
        printf("Error at %s line %d: Line is too big, maximum 80 characters in each line is allowed\n", \
        filename, lineCount);\
        while ((c = fgetc(input)) != EOF && c != '\n');\
        macroErrors = 1;\
        continue;\
    }
/*Check for double macro definition*/
#define DOUBLE_MACRO_DEFINITION(lineCount, filename) \
    printf("Error at %s line %d: Double macro definition\n", filename, lineCount);\
    macroErrors = 1;\
    continue;\

/*Get macro name and return its content
according to the macros linked list, return NULL if not found*/
static char *find_macro_content(Macro macroList, char* name) {
    /*Initialize variables*/
    char *content = NULL;
    Macro current = macroList;
    int isFound = 0;
    char nextChar;

    /*Iterate on the macro list and look for the macro name*/
    while (current != NULL && !isFound) {
        /*Get the next character after the macro name*/
        nextChar = *(name + strlen(macro_get_name(current)));

        /*If the macro name equal to one of the macro names at the list,
          return its content*/
        if (strncmp(macro_get_name(current), name, strlen(macro_get_name(current))) == 0 &&
            (isspace(nextChar) || !nextChar)) {
            content = (char *)malloc(strlen(macro_get_content(current))+1);
            strcpy(content, macro_get_content(current));
            isFound = 1;
        }
        current = macro_get_next(current);
    }
    return content;
}

/*Create a new macro node and return it*/
static Macro insert_macro(Macro macroList, char *name, char *content) {
    /*Create a new macro node*/
    Macro newMacro = macro_create();

    /*initialize the node's values to the input arguments*/
    macro_set_name(newMacro, name);
    macro_set_content(newMacro, content);
    macro_set_next(newMacro, macroList);

    /*Return the node*/
    return newMacro;
}

/*Write to the output file the content of the input file
 with the deployed macros*/
int deploy_macros(char *filename, FILE *input, FILE *output, Macro macrosList) {
    /*Initialize variables*/
    char line[LINE_SIZE];
    char *command;
    int isMacroContent = 0;
    char macroName[LABEL_SIZE];
    int c; /*Used only when triggering line size error*/
    int lineCount = 0;
    int macroErrors = 0; /*Return Value. will change to 1 if there are macro errors*/
    char *currentMacroData = NULL; /*To search in the macros list*/
    int isFirstMacroContentLine = TRUE; /*A flag to mark the first line inside macro content*/
    int currentMacroContentSize = 0; /*To keep the macro content size for the realloc process*/
    char *currentMacroContent = NULL; /*To keep a macro content*/
    char *tempMacroContent = NULL; /*For realloc memory for macro content*/

    while (fgets(line, LINE_SIZE, input) != NULL) {
        lineCount++;
        VALIDATE_LINE_SIZE(line, lineCount, filename)
        command = skip_first_spaces(line);

        /*If we are not inside macro content*/
        if (!isMacroContent) {
            /*If the start of the line is not a saved word,
             search it's first word in the macros list*/
            if (!is_saved_word(command)) {
                currentMacroData = find_macro_content(macrosList,command);
            }

            /*If the start of the line is a call to a macro*/
            if (currentMacroData != NULL) {
                /*Check for extra text after macro call*/
                command = skip_label(command, macroName, FALSE);
                EXTRA_TEXT(command[0], lineCount, filename)
                /*Write the content of the macro instead of the macro call
                 in the output file*/
                fprintf(output, "%s", currentMacroData);
                currentMacroData = NULL;
                continue;
            }

            /*If the start of the line is mcro command*/
            if (!strncmp("mcro", command, MCRO)) {
                /*Skip the mcro command*/
                command = command + MCRO;
                command = skip_first_spaces(command);
                /*Check if the macro name is a saved word*/
                IS_MACRO_SAVED_WORD(command, lineCount, filename)
                /*Check if the macro name already in the list*/
                if(find_macro_content(macrosList, command) != NULL) {
                    DOUBLE_MACRO_DEFINITION(lineCount, filename)
                }
                /*Mark that we are inside macro content*/
                isMacroContent = 1;
                /*Mark that we are in the first line of the macro content*/
                isFirstMacroContentLine = 1;
                /*Skip and keep the macro's name*/
                command = skip_label(command, macroName, FALSE);
                /*Check for illegal macro name*/
                ILLEGAL_MACRO_NAME(command)
                /*Check for extra text after macro definition*/
                EXTRA_TEXT(command[0], lineCount, filename)

            }

            /*If the line is just a regular line and not a call
              or a definition of a macro, write it to the output
              file as is*/
            else {
                fprintf(output, "%s", line);
            }
        }

        /*If we are inside macro content*/
        else {

            /*If the line is endmcro command*/
            if (!strncmp("endmcro", command, ENDMCRO)) {
                /*Check for extra text after macro definition*/
                command = command + ENDMCRO;
                EXTRA_TEXT(command[0], lineCount, filename)
                /*Mark that we are no longer inside macro content*/
                isMacroContent = 0;
                /*Insert the macro to the macros list*/
                macrosList = insert_macro(macrosList, macroName,
                                          currentMacroContent);
                currentMacroContentSize = 0;
                currentMacroContent = NULL;
            }

            /*If the line is not endmcro command*/
            else {

                /*Update the macro content size*/
                currentMacroContentSize += (int)(strlen(command)+1);
                tempMacroContent = (char *)realloc(currentMacroContent,
                                                   currentMacroContentSize*sizeof(char));
                MEMORY_ALLOCATION_ERROR(tempMacroContent)
                currentMacroContent = tempMacroContent;

                /*If the line is the first line in the macro content*/
                if(isFirstMacroContentLine) {
                    strcpy(currentMacroContent, command);
                    /*Mark that we are no longer in the first line in the macro content*/
                    isFirstMacroContentLine = 0;
                }
                /*If the line is not the first line in the macro content*/
                else {
                    strcat(currentMacroContent, command);
                }
            }
        }
    }

    /*Release the allocated memory*/
    free(currentMacroData);
    free(currentMacroContent);
    free_macros(&macrosList);
    return macroErrors;
}