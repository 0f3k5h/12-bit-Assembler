#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

#include "structures.h"

/*Write to the output file the content of the input file
 with the deployed macros*/
int deploy_macros(char *filename, FILE *input, FILE *output, Macro macrosList);

#endif /*PRE_ASSEMBLER_H*/