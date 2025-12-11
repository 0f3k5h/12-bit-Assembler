#ifndef EXTERN_STRUCTURE_H
#define EXTERN_STRUCTURE_H

#include <stdlib.h>

/*Define a pointer for the private structure implemented in the source file*/
typedef struct ExternPrivate *Extern;

/*Return the size of the Extern structure*/
size_t get_size_of_extern();
/*Create a new extern and return it*/
Extern extern_create();
/*Return the name of an Extern*/
char *extern_get_name(Extern input);
/*Return the useAddress of an Extern*/
int extern_get_useAddress(Extern input);
/*Return the next of an Extern*/
Extern extern_get_next(Extern input);
/*Set the name of the input extern to be newName*/
void extern_set_name(Extern input, char *newName);
/*Set the useAddress of the input extern to be newUseAddress*/
void extern_set_useAddress(Extern input, int newUseAddress);
/*Set the next of the input extern to be newNext*/
void extern_set_next(Extern input, Extern newNext);
/*Free the allocated memory of the list*/
void free_externs(Extern *externList);

#endif /*EXTERN_STRUCTURE_H*/
