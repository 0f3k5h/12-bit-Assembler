/*
labelStructure.c:
Define the Label structure and its functions.
*/

#include "labelStructure.h"
#include "utilities.h"

/*A linked list to keep the label used in the file*/
struct LabelPrivate{
    char *name;
    int address;
    int lineNumber;
    int type; /*1 for relocatable, 2 for external*/
    struct LabelPrivate *next;
}LabelPrivate;

/*Return the size of the Label structure*/
size_t get_size_of_label() {
    return sizeof(LabelPrivate);
}
/*Create a new label and return it*/
Label label_create() {
    Label newLabel = (Label)malloc(get_size_of_label());
    MEMORY_ALLOCATION_ERROR(newLabel)
    return newLabel;
}
/*Return the name of a label*/
char *label_get_name(Label input) {
    return input->name;
}
/*Return the address of a label*/
int label_get_address(Label input) {
    return input->address;
}
/*Return the lineNumber of a label*/
int label_get_lineNumber(Label input) {
    return input->lineNumber;
}
/*Return the type of label*/
int label_get_type(Label input) {
    return input->type;
}
/*Return the next of a label*/
Label label_get_next(Label input) {
    return input->next;
}
/*Set the name of the input label to be newName*/
void label_set_name(Label input, char *newName) {
    input->name = (char *)malloc(sizeof(char)*(strlen(newName)+1));
    MEMORY_ALLOCATION_ERROR(input->name)
    strcpy(input->name, newName);
}
/*Set the address of the input label to be newAddress*/
void label_set_address(Label input, int newAddress) {
    input->address = newAddress;
}
/*Set the lineNumber of the input label to be newLineNumber*/
void label_set_lineNumber(Label input, int newLineNumber) {
    input->lineNumber = newLineNumber;
}
/*Set the type of the input label to be newAddress*/
void label_set_type(Label input, int newType) {
    input->type = newType;
}
/*Set the next of the input label to be newNext*/
void label_set_next(Label input, Label newNext) {
    input->next = newNext;
}
/*Free the allocated memory of the list*/
void free_labels(Label *labelList) {
    while(*labelList != NULL) {
        Label temp = *labelList;
        *labelList = label_get_next(*labelList);
        free(temp->name);
        free(temp);
    }
}