/*
assembler.c:
The entry point of the program, get the command line arguments.
*/

#include "assembler.h"

int main(int argc, char *argv[]) {

    /*Start the program routine*/
    if (create_output_files(argc, argv))
    {
        return ERROR;
    }
    return DONE;
}
