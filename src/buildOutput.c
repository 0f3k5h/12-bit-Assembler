/*
buildOutput.c:
Create the output files for every input file.
*/


#include "buildOutput.h"
#include "preAssembler.h"
#include "firstPass.h"
#include "secondPass.h"
#include "base64Conversion.h"

/*Macros*/
#define MIN_COMMAND_LINE_ARGUMENTS 2
#define FIRST_INPUT_FILE_INDEX 1
#define AS_SUFFIX ".as"
#define AM_SUFFIX ".am"
#define OB_SUFFIX ".ob"
#define ENT_SUFFIX ".ent"
#define EXT_SUFFIX ".ext"
/*Handle with error in file opening command*/
#define FILE_OPENING_ERROR(file) \
    if(file == NULL) { \
        printf("Error opening file %s\n", file);\
        exit(ERROR);\
    }

/*Return a file name in the format of fileName.suffix*/
static char *create_file_name(char *fileName, char *suffix) {

    /*Allocate enough memory space for the full file name*/
    char *fullFileName = (char *)malloc(sizeof(char)*(strlen(fileName) + sizeof(suffix)+1));
    MEMORY_ALLOCATION_ERROR(fullFileName)

    /*Prepare the file name*/
    strcpy(fullFileName, fileName);
    strcat(fullFileName, suffix);

    return fullFileName;
}

/*Open the file "filename.suffix" for reading and assign fileBuffer to point it*/
static FILE *open_file(char *fileName, char *suffix, char *mode) {
    /*Create the file name*/
    char *fullFileName = create_file_name(fileName, suffix);

    /*Open the file*/
    FILE *fileBuffer = fopen(fullFileName, mode);
    FILE_OPENING_ERROR(fullFileName)

    free(fullFileName);
    return fileBuffer;
}

/*Create output files of an input file given as argument*/
static void handle_single_input_file(char *inputFile) {
    /*Initialize file buffer variables*/
    FILE *amFile;
    FILE *objectFile;
    FILE *externFile;
    FILE *entryFile;
    FILE *asFile;
    /*Initialize filenames buffer variables*/
    char *inputFileName;
    char *amFileName;
    /*Initialize the linked lists*/
    Macro macrosList = NULL;
    Symbol symbolTable = NULL;
    Entry entriesTable = NULL;
    Extern externalsTable = NULL;
    Label labelsTable = NULL;
    /*Initialize the arrays represented the memory and there pointers*/
    char codeArr[MEMORY_SIZE][WORD_SIZE];
    char dataArr[MEMORY_SIZE][WORD_SIZE];
    int cc = MEMORY_BASE_ADDRESS;
    int dc = MEMORY_BASE_ADDRESS;
    int i;

    /*Create file names for the .as and .am file*/
    inputFileName = create_file_name(inputFile, AS_SUFFIX);
    amFileName = create_file_name(inputFile, AM_SUFFIX);

    /*Open the input file for reading*/
    asFile = open_file(inputFile, AS_SUFFIX, "r");

    /*Open the am file for writing*/
    amFile = open_file(inputFile, AM_SUFFIX, "w");

    /*Write the am file, continue to the first pass just if there are no errors*/
    if(deploy_macros(inputFileName, asFile, amFile, macrosList)) {
        printf("Errors at the pre Assembler stage in %s, didn't continue to the first pass.\n",
        inputFileName);
        return;
    }
    free(inputFileName);
    fclose(asFile);
    fclose(amFile);

    /*Open the am file for reading*/
    amFile = fopen(amFileName, "r");
    FILE_OPENING_ERROR(amFileName)

    /*Perform first pass,
      continue to the second pass just if there are no errors*/
    if(first_pass(amFile, amFileName, &cc, &dc, &symbolTable, &entriesTable,
                  &labelsTable, codeArr, dataArr)) {
        printf("Errors at the first pass stage in %s, didn't continue to the second pass.\n",
        inputFile);
        return;
    }
    fclose(amFile);

    /*Perform second pass,
      continue to the output files creation just if there are no errors*/
    if(second_pass(amFileName, &symbolTable, &entriesTable,
                   &externalsTable, &labelsTable, codeArr)) {
        printf("Errors at the second pass stage in %s, didn't make output files.\n",
        inputFile);
        return;
    }
    free(amFileName);

    /*Object file creation*/
    objectFile = open_file(inputFile, OB_SUFFIX, "w");
    /*Write title line*/
    fprintf(objectFile, "%d %d\n", cc-MEMORY_BASE_ADDRESS, dc-MEMORY_BASE_ADDRESS);
    /*Write the code section to the object file*/
    for(i = 0; i<cc-MEMORY_BASE_ADDRESS; i++) {
        fprintf(objectFile,"%s\n" ,
                convert_to_base64(codeArr[MEMORY_BASE_ADDRESS+i]));
    }
    /*Write the data section to the object file*/
    for(i = 0; i<dc-MEMORY_BASE_ADDRESS; i++) {
        fprintf(objectFile, "%s\n" ,
                convert_to_base64(dataArr[MEMORY_BASE_ADDRESS+i]));
    }
    fclose(objectFile);

    /*Externals file creation,
    Create the externals file just if there are externals*/
    if (externalsTable != NULL) {
        externFile = open_file(inputFile, EXT_SUFFIX, "w");

        /*Write the externals to the externals file*/
        while(externalsTable != NULL) {
            fprintf(externFile,"%s\t%d\n" ,
                    extern_get_name(externalsTable), extern_get_useAddress(externalsTable));
            externalsTable = extern_get_next(externalsTable);
        }
        fclose(externFile);
    }

    /*Entries file creation,
    Create the entries file just if there are entries*/
    if (entriesTable != NULL) {
        entryFile = open_file(inputFile, ENT_SUFFIX, "w");

        /*Write the entries to the entries file*/
        while(entriesTable != NULL) {
            fprintf(entryFile,"%s\t%d\n" ,
                    entry_get_name(entriesTable), entry_get_address(entriesTable));
            entriesTable = entry_get_next(entriesTable);
        }
        fclose(entryFile);
    }

    /*Release the allocated memory of the lists*/
    free_entries(&entriesTable);
    free_externs(&externalsTable);
    free_labels(&labelsTable);
    free_symbols(&symbolTable);
}

/*Iterate through fileList and handle each filename inside it*/
int create_output_files(int fileNum, char *fileList[]) {
    int i;

    /*Check if got command line arguments*/
    if (fileNum < MIN_COMMAND_LINE_ARGUMENTS)
    {
        printf("Usage: %s <file1> <file2> ... <fileN>\n", fileList[0]);
        return ERROR;
    }

    /*Handle all the input files*/
    for (i = FIRST_INPUT_FILE_INDEX; i < fileNum; i++) {
        handle_single_input_file(fileList[i]);
    }
    return DONE;
}

