#ifndef COMMANDS_HANDLING_H
#define COMMANDS_HANDLING_H

/*This function return the index of the given command at the commands array*/
int get_command_name(char *command, char *commands[]);
/*Handle with a command type line from the current input file*/
int check_command(char *command, int commandName, char *commands[COMMANDS_NUM],
                  int *cc, int *dc, char codeArr[MEMORY_SIZE][WORD_SIZE],
                  int *memoryFull, int lineCount, char *filename, Label *labelsTable);

#endif /*COMMANDS_HANDLING_H*/
