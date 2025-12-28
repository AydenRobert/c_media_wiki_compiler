# Define c compiler
CC=clang

# Names of the 'packages'
COMPILER_NAME = mw_compiler
CLI_NAME = mw_cli

# src files
SRC_COMPILER = compiler/src
SRC_CLI = cli/src

# temp
SRC_C_TOOLS = /home/ayden/workspace/github.com/AydenRobert/c_tools/src

# obj files
OBJ_COMPILER = obj/compiler
OBJ_CLI = obj/cli

# bin dir
BIN_DIR = bin

# expands to all the source files
COMPILER_SOURCES = $(shell find $(SRC_COMPILER) -name "*.c")
CLI_SOURCES = $(shell find $(SRC_CLI) -name "*.c")

# expands to all the object files
COMPILER_OBJECTS = $(patsubst $(SRC_COMPILER)/%.c, $(OBJ_COMPILER)/%.o, $(COMPILER_SOURCES))
CLI_OBJECTS = $(patsubst $(SRC_CLI)/%.c, $(OBJ_CLI)/%.o, $(CLI_SOURCES))

# the final targets
COMPILER_TARGET = $(BIN_DIR)/lib$(COMPILER_NAME).so
CLI_TARGET = $(BIN_DIR)/$(CLI_NAME)

# c specific flags
DEFINES = -DDOEXPORT
INCLUDE_FLAGS = -I$(SRC_COMPILER) -I$(SRC_C_TOOLS)
CFLAGS = -g -Wall -Werror -Wvarargs -fPIC

# generic so linker flags
LINKER_FLAGS_SO = -shared -fPIC

## specific flags per 'package'
LINKER_FLAGS_COMPILER = $(LINKER_FLAGS_SO)
LINKER_FLAGS_CLI = -ldl -L$(BIN_DIR) -l$(COMPILER_NAME) -Wl,-rpath,'$$ORIGIN'

.PHONY: all compiler cli clean

all: clean $(COMPILER_TARGET) $(CLI_TARGET)

compiler: $(COMPILER_TARGET)

$(COMPILER_TARGET): $(COMPILER_OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(COMPILER_OBJECTS) -o $@ $(LINKER_FLAGS_COMPILER)

$(OBJ_COMPILER)/%.o: $(SRC_COMPILER)/%.c
	@echo "Compiling $<..."
	@mkdir -p $(@D)
	$(CC) -c $< -o $@ $(CFLAGS) $(INCLUDE_FLAGS) $(DEFINES)

cli: $(CLI_TARGET)

$(CLI_TARGET): $(CLI_OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CLI_OBJECTS) -o $@ $(LINKER_FLAGS_CLI)

$(OBJ_CLI)/%.o: $(SRC_CLI)/%.c
	@echo "Compiling $<..."
	@mkdir -p $(@D)
	$(CC) -c $< -o $@ $(CFLAGS) $(DEFINES) $(INCLUDE_FLAGS)

clean:
	rm -rf obj $(BIN_DIR)
