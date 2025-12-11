#ifndef MACRO_STRUCTURE_H
#define MACRO_STRUCTURE_H

#include <stdlib.h>

/*Define a pointer for the private structure implemented in the source file*/
typedef struct MacroPrivate *Macro;

/*Return the size of the Macro structure*/
size_t get_size_of_macro();
/*Create a new macro and return it*/
Macro macro_create();
/*Return the name of a Macro*/
char *macro_get_name(Macro input);
/*Return the content of a Macro*/
char *macro_get_content(Macro input);
/*Return the next of a Macro*/
Macro macro_get_next(Macro input);
/*Set the name of the input Macro to be newName*/
void macro_set_name(Macro input, char *newName);
/*Set the content of the input Macro to be newContent*/
void macro_set_content(Macro input, char *newContent);
/*Set the next of the input macro to be newNext*/
void macro_set_next(Macro input, Macro newNext);
/*Free the allocated memory of the list*/
void free_macros(Macro *macroList);

#endif /*MACRO_STRUCTURE_H*/
