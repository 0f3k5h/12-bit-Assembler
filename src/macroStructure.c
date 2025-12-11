/*
macroStructure.c:
Define the Macro structure and its functions.
*/

#include "macroStructure.h"
#include "utilities.h"

/*A linked list for the macros table*/
struct MacroPrivate {
    char *name;
    char *content;
    struct MacroPrivate *next;
}MacroPrivate;

/*Return the size of the Macro structure*/
size_t get_size_of_macro() {
    return sizeof(MacroPrivate);
}

/*Create a new macro and return it*/
Macro macro_create() {
    Macro newMacro = (Macro)malloc(get_size_of_macro());
    MEMORY_ALLOCATION_ERROR(newMacro)
    return newMacro;
}
/*Return the name of a Macro*/
char *macro_get_name(Macro input) {
    return input->name;
}
/*Return the content of a Macro*/
char *macro_get_content(Macro input) {
    return input->content;
}
/*Return the next of a Macro*/
Macro macro_get_next(Macro input) {
    return input->next;
}
/*Set the name of the input Macro to be newName*/
void macro_set_name(Macro input, char *newName) {
    input->name = (char *)malloc(sizeof(char)*(strlen(newName)+1));
    MEMORY_ALLOCATION_ERROR(input->name)
    strcpy(input->name, newName);
}
/*Set the content of the input Macro to be newContent*/
void macro_set_content(Macro input, char *newContent) {
    input->content = (char *)malloc(sizeof(char)*(strlen(newContent)+1));
    MEMORY_ALLOCATION_ERROR(input->content)
    strcpy(input->content, newContent);
}
/*Set the next of the input macro to be newNext*/
void macro_set_next(Macro input, Macro newNext) {
    input->next = newNext;
}
/*Free the allocated memory of the list*/
void free_macros(Macro *macroList) {
    while(*macroList != NULL) {
        Macro temp = *macroList;
        *macroList = macro_get_next(*macroList);
        free(temp->name);
        free(temp);
    }
}