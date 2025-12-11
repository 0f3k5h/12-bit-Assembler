#ifndef ENTRY_STRUCTURE_H
#define ENTRY_STRUCTURE_H

#include <stdlib.h>

/*Define a pointer for the private structure implemented in the source file*/
typedef struct EntryPrivate *Entry;

/*Return the size of the Entry structure*/
size_t get_size_of_entry();
/*Create a new entry and return it*/
Entry entry_create();
/*Return the name of an Entry*/
char *entry_get_name(Entry input);
/*Return the address of an Entry*/
int entry_get_address(Entry input);
/*Return the type of Entry*/
int entry_get_lineNumber(Entry input);
/*Return the next of an Entry*/
Entry entry_get_next(Entry input);
/*Set the name of the input entry to be newName*/
void entry_set_name(Entry input, char *newName);
/*Set the address of the input entry to be newAddress*/
void entry_set_address(Entry input, int newAddress);
/*Set the lineNumber of the input entry to be newLineNumber*/
void entry_set_lineNumber(Entry input, int newLineNumber);
/*Set the next of the input entry to be newNext*/
void entry_set_next(Entry input, Entry newNext);
/*Free the allocated memory of the list*/
void free_entries(Entry *entryList);

#endif /*ENTRY_STRUCTURE_H*/
