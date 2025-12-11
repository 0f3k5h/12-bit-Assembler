/*
externStructure.c:
Define the Extern structure and its functions.
*/


#include "externStructure.h"
#include "utilities.h"

/*A linked list for the externals table*/
struct ExternPrivate{
    char *name;
    int useAddress;
    struct ExternPrivate *next;
}ExternPrivate;

/*Return the size of the Extern structure*/
size_t get_size_of_extern() {
    return sizeof(ExternPrivate);
}
/*Create a new extern and return it*/
Extern extern_create() {
    Extern newExtern = (Extern)malloc(get_size_of_extern());
    MEMORY_ALLOCATION_ERROR(newExtern)
    return newExtern;
}
/*Return the name of an Extern*/
char *extern_get_name(Extern input) {
    return input->name;
}
/*Return the useAddress of an Extern*/
int extern_get_useAddress(Extern input) {
    return input->useAddress;
}
/*Return the next of an Extern*/
Extern extern_get_next(Extern input) {
    return input->next;
}
/*Set the name of the input extern to be newName*/
void extern_set_name(Extern input, char *newName) {
    input->name = (char *)malloc(sizeof(char)*(strlen(newName)+1));
    MEMORY_ALLOCATION_ERROR(input->name)
    strcpy(input->name, newName);
}
/*Set the useAddress of the input extern to be newUseAddress*/
void extern_set_useAddress(Extern input, int newUseAddress) {
    input->useAddress = newUseAddress;
}
/*Set the next of the input extern to be newNext*/
void extern_set_next(Extern input, Extern newNext) {
    input->next = newNext;
}
/*Free the allocated memory of the list*/
void free_externs(Extern *externList) {
    while(*externList != NULL) {
        Extern temp = *externList;
        *externList = extern_get_next(*externList);
        free(temp->name);
        free(temp);
    }
}