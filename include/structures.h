#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "utilities.h"
#include "macroStructure.h"
#include "symbolStructure.h"
#include "entryStructure.h"
#include "externStructure.h"
#include "labelStructure.h"

/*Insert a new label to the labels list*/
void insert_label(Label *labelsTable, char *name, int address , int lineCount);
/*Insert a new entry to the entries list*/
void insert_entry(Entry *entriesTable, char *name, char *filename, int lineCount);
/*Insert a new symbol to the symbol table*/
void insert_symbol(Symbol *symbolTable, char *name, int value, int type,
                   int section, char *filename, int lineCount);
/*Update the data symbols with the value of the code section size*/
void update_symbol_table(Symbol *symbolTable, int codeSectionSize);
/*Insert a new extern to the externals table*/
void insert_extern(Extern *externalsTable, char *name, int useAddress);

#endif /*STRUCTURES_H*/
