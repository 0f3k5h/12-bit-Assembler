# Compiler and Flags
CC = gcc
# -Iinclude tells the compiler to look in the 'include' folder for headers
CFLAGS = -Wall -ansi -pedantic -Iinclude

# List of Object files (placed in obj/ folder)
OBJS = obj/assembler.o obj/firstPass.o obj/secondPass.o obj/utilities.o \
       obj/preAssembler.o obj/structures.o obj/macroStructure.o \
       obj/symbolStructure.o obj/entryStructure.o obj/externStructure.o \
       obj/labelStructure.o obj/base64Conversion.o obj/buildOutput.o \
       obj/instructionsHandling.o obj/commandsHandling.o obj/firstPassUtilities.o

# Link everything together
assembler: $(OBJS)
	$(CC) $(OBJS) $(CFLAGS) -o assembler

# Individual Compilation Rules

obj/assembler.o: src/assembler.c include/assembler.h
	$(CC) -c src/assembler.c $(CFLAGS) -o obj/assembler.o

obj/firstPass.o: src/firstPass.c include/firstPass.h
	$(CC) -c src/firstPass.c $(CFLAGS) -o obj/firstPass.o

obj/secondPass.o: src/secondPass.c include/secondPass.h
	$(CC) -c src/secondPass.c $(CFLAGS) -o obj/secondPass.o

obj/utilities.o: src/utilities.c include/utilities.h
	$(CC) -c src/utilities.c $(CFLAGS) -o obj/utilities.o

obj/preAssembler.o: src/preAssembler.c include/preAssembler.h
	$(CC) -c src/preAssembler.c $(CFLAGS) -o obj/preAssembler.o

obj/structures.o: src/structures.c include/structures.h
	$(CC) -c src/structures.c $(CFLAGS) -o obj/structures.o

obj/macroStructure.o: src/macroStructure.c include/macroStructure.h
	$(CC) -c src/macroStructure.c $(CFLAGS) -o obj/macroStructure.o

obj/symbolStructure.o: src/symbolStructure.c include/symbolStructure.h
	$(CC) -c src/symbolStructure.c $(CFLAGS) -o obj/symbolStructure.o

obj/entryStructure.o: src/entryStructure.c include/entryStructure.h
	$(CC) -c src/entryStructure.c $(CFLAGS) -o obj/entryStructure.o

obj/externStructure.o: src/externStructure.c include/externStructure.h
	$(CC) -c src/externStructure.c $(CFLAGS) -o obj/externStructure.o

obj/labelStructure.o: src/labelStructure.c include/labelStructure.h
	$(CC) -c src/labelStructure.c $(CFLAGS) -o obj/labelStructure.o

obj/base64Conversion.o: src/base64Conversion.c include/base64Conversion.h
	$(CC) -c src/base64Conversion.c $(CFLAGS) -o obj/base64Conversion.o

obj/buildOutput.o: src/buildOutput.c include/buildOutput.h
	$(CC) -c src/buildOutput.c $(CFLAGS) -o obj/buildOutput.o

obj/instructionsHandling.o: src/instructionsHandling.c include/instructionsHandling.h
	$(CC) -c src/instructionsHandling.c $(CFLAGS) -o obj/instructionsHandling.o

obj/commandsHandling.o: src/commandsHandling.c include/commandsHandling.h
	$(CC) -c src/commandsHandling.c $(CFLAGS) -o obj/commandsHandling.o

obj/firstPassUtilities.o: src/firstPassUtilities.c include/firstPassUtilities.h
	$(CC) -c src/firstPassUtilities.c $(CFLAGS) -o obj/firstPassUtilities.o

# Clean up build files
clean:
	rm -f obj/*.o assembler
