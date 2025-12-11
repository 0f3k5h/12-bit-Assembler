#ifndef LABEL_STRUCTURE_H
#define LABEL_STRUCTURE_H

#include <stdlib.h>

/*Define a pointer for the private structure implemented in the source file*/
typedef struct LabelPrivate *Label;

/*Return the size of the Label structure*/
size_t get_size_of_label();
/*Create a new label and return it*/
Label label_create();
/*Return the name of a label*/
char *label_get_name(Label input);
/*Return the address of a label*/
int label_get_address(Label input);
/*Return the lineNumber of a label*/
int label_get_lineNumber(Label input);
/*Return the type of label*/
int label_get_type(Label input);
/*Return the next of a label*/
Label label_get_next(Label input);
/*Set the name of the input label to be newName*/
void label_set_name(Label input, char *newName);
/*Set the address of the input label to be newAddress*/
void label_set_address(Label input, int newAddress);
/*Set the lineNumber of the input label to be newLineNumber*/
void label_set_lineNumber(Label input, int newLineNumber);
/*Set the type of the input label to be newAddress*/
void label_set_type(Label input, int newType);
/*Set the next of the input label to be newNext*/
void label_set_next(Label input, Label newNext);
/*Free the allocated memory of the list*/
void free_labels(Label *labelList);

#endif /*LABEL_STRUCTURE_H*/
