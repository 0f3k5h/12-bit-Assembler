/*
symbolStructure.c:
Define the Symbol structure and its functions.
*/

#include "symbolStructure.h"
#include "utilities.h"

/*A linked list for the symbol table*/
struct SymbolPrivate {
    char *name;
    int value; /*The address of the symbol*/
    int type; /*1 for relocatable, 2 for external*/
    int section; /*1 for code, 2 for data*/
    struct SymbolPrivate *next;
}SymbolPrivate;

/*Return the size of the Symbol structure*/
size_t get_size_of_symbol() {
    return sizeof(SymbolPrivate);
}

/*Create a new symbol and return it*/
Symbol symbol_create() {
    Symbol newSymbol = (Symbol)malloc(get_size_of_symbol());
    MEMORY_ALLOCATION_ERROR(newSymbol)
    return newSymbol;
}
/*Return the name of a Symbol*/
char *symbol_get_name(Symbol input) {
    return input->name;
}
/*Return the value of a Symbol*/
int symbol_get_value(Symbol input) {
    return input->value;
}
/*Return the type of Symbol*/
int symbol_get_type(Symbol input) {
    return input->type;
}
/*Return the section of a Symbol*/
int symbol_get_section(Symbol input) {
    return input->section;
}
/*Return the next of a Symbol*/
Symbol symbol_get_next(Symbol input) {
    return input->next;
}

/*Set the name of the input symbol to be newName*/
void symbol_set_name(Symbol input, char *newName) {
    input->name = (char *)malloc(sizeof(char)*(strlen(newName)+1));
    MEMORY_ALLOCATION_ERROR(input->name)
    strcpy(input->name, newName);
}
/*Set the value of the input symbol to be newValue*/
void symbol_set_value(Symbol input, int newValue) {
    input->value = newValue;
}
/*Set the type of the input symbol to be newType*/
void symbol_set_type(Symbol input, int newType) {
    input->type = newType;
}
/*Set the section of the input symbol to be newSection*/
void symbol_set_section(Symbol input, int newSection) {
    input->section = newSection;
}
/*Set the next of the input symbol to be newNext*/
void symbol_set_next(Symbol input, Symbol newNext) {
    input->next = newNext;
}
/*Free the allocated memory of the list*/
void free_symbols(Symbol *symbolList) {
    while(*symbolList != NULL) {
        Symbol temp = *symbolList;
        *symbolList = symbol_get_next(*symbolList);
        free(temp->name);
        free(temp);
    }
}