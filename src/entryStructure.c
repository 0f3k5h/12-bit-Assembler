/*
entryStructure.c:
Define the Entry structure and its functions.
*/

#include "entryStructure.h"
#include "utilities.h"

/*A linked list for the entries table*/
struct EntryPrivate{
    char *name;
    int address;
    int lineNumber;
    struct EntryPrivate *next;
}EntryPrivate;

/*Return the size of the Entry structure*/
size_t get_size_of_entry() {
    return sizeof(EntryPrivate);
}
/*Create a new entry and return it*/
Entry entry_create() {
    Entry newEntry = (Entry)malloc(get_size_of_entry());
    MEMORY_ALLOCATION_ERROR(newEntry)
    return newEntry;
}
/*Return the name of an Entry*/
char *entry_get_name(Entry input) {
    return input->name;
}
/*Return the address of an Entry*/
int entry_get_address(Entry input) {
    return input->address;
}
/*Return the type of Entry*/
int entry_get_lineNumber(Entry input) {
    return input->lineNumber;
}
/*Return the next of an Entry*/
Entry entry_get_next(Entry input) {
    return input->next;
}
/*Set the name of the input entry to be newName*/
void entry_set_name(Entry input, char *newName) {
    input->name = (char *)malloc(sizeof(char)*(strlen(newName)+1));
    MEMORY_ALLOCATION_ERROR(input->name)
    strcpy(input->name, newName);
}
/*Set the address of the input entry to be newAddress*/
void entry_set_address(Entry input, int newAddress) {
    input->address = newAddress;
}
/*Set the lineNumber of the input entry to be newLineNumber*/
void entry_set_lineNumber(Entry input, int newLineNumber) {
    input->lineNumber = newLineNumber;
}
/*Set the next of the input entry to be newNext*/
void entry_set_next(Entry input, Entry newNext) {
    input->next = newNext;
}
/*Free the allocated memory of the list*/
void free_entries(Entry *entryList) {
    while(*entryList != NULL) {
        Entry temp = *entryList;
        *entryList = entry_get_next(*entryList);
        free(temp->name);
        free(temp);
    }
}