#ifndef SYMBOL_STRUCTURE_H
#define SYMBOL_STRUCTURE_H

#include <stdlib.h>

/*Define a pointer for the private structure implemented in the source file*/
typedef struct SymbolPrivate *Symbol;

/*Return the size of the Symbol structure*/
size_t get_size_of_symbol();
/*Create a new symbol and return it*/
Symbol symbol_create();
/*Return the name of a Symbol*/
char *symbol_get_name(Symbol input);
/*Return the value of a Symbol*/
int symbol_get_value(Symbol input);
/*Return the type of Symbol*/
int symbol_get_type(Symbol input);
/*Return the section of a Symbol*/
int symbol_get_section(Symbol input);
/*Return the next of a Symbol*/
Symbol symbol_get_next(Symbol input);
/*Set the name of the input symbol to be newName*/
void symbol_set_name(Symbol input, char *newName);
/*Set the value of the input symbol to be newValue*/
void symbol_set_value(Symbol input, int newValue);
/*Set the type of the input symbol to be newType*/
void symbol_set_type(Symbol input, int newType);
/*Set the section of the input symbol to be newSection*/
void symbol_set_section(Symbol input, int newSection);
/*Set the next of the input symbol to be newNext*/
void symbol_set_next(Symbol input, Symbol newNext);
/*Free the allocated memory of the list*/
void free_symbols(Symbol *symbolList);

#endif /*SYMBOL_STRUCTURE_H*/
