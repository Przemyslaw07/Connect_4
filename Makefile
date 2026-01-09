# APP INFO
#

APP_NAME 	?= connect_4

# ------------------------------------------------------------
# COMPILER AND FLAGS
#

CXX			:= g++
CXXFLAGS	:= -std=c++20
CPPFLAGS	 = -I $(DIR_INC_CORE) -I $(DIR_INC_GAME)
LDFLAGS 	 = -L $(DIR_BLD_LIB_CORE) -l$(CORE_LIB_NAME)

# ------------------------------------------------------------
# BUILD MODE FLAGS
#

BUILD_MODE 	?= debug

ifeq ($(BUILD_MODE),debug)
	CXXFLAGS += -O0 -Wall -Wextra -Werror -Wpedantic -g
else ifeq ($(BUILD_MODE),release)
	CXXFLAGS += -O3
endif

# ------------------------------------------------------------
# BUILD OS DETECTION
# Gets information on what system the TARGET is built on.
#

ifeq ($(OS),Windows_NT)
	BUILD_OS 	:= Windows
else
	BUILD_OS	:= $(shell uname -s | tr '[:upper:]' '[:lower:]')
endif

# Makes sure that make won't try to go further if the architecture doesn't match or is not found (unexpected names and stuff).
ifdef BUILD_ARCH_ERR
$(error $(BUILD_ARCH_ERR))
endif

# Build OS specific commands and directory separators (mostly for compliance with cmd, because maybe someone uses it, even with GNU tools)
ifeq ($(BUILD_OS),windows)
	SEP 		:= \\
	MKDIR		:= mkdir
	RMDIR		:= rd /s /q
	RM			:= del /f /q
	LIB_EXT		:= .lib
	EXE_EXT		:= .exe
	RUN			 = $(TARGET)
else ifeq ($(BUILD_OS),linux)
	SEP 		:= /
	MKDIR		:= mkdir -p
	RMDIR		:= rm -rf
	RM			:= rm -f
	LIB_EXT		:= .a
	EXE_EXT		:=
	RUN			 = ./$(TARGET)
else
# Defining error if not matching
define BUILD_OS_ERR
System name matches none of the expected!
	Expected: windows, linux
	Detected: $(BUILD_OS)
endef
endif

# Makes sure that make won't try to go further if the system doesn't match.
ifdef BUILD_OS_ERR
$(error $(BUILD_OS_ERR))
endif

# ------------------------------------------------------------
# HOST PLATFORM
# This part defines which system and architecture the TARGET is built for.
# This allows cross-compilation, if needed.
#

# Build system by default.
# If not explicitly set, puts a dummy value.
HOST_OS		?= build_os

ifneq ($(HOST_OS),build_os)
	OS_FLAG	:= $(HOST_OS)
endif

# Build architecture by default.
# If not explicitly set, puts a dummy value.
HOST_ARCH	?= build_arch

ifneq ($(HOST_ARCH),build_arch)
	ARCH_FLAG := $(HOST_ARCH)
endif

# ------------------------------------------------------------
# DIRECTORIES
#

DIR_SRC				:= src
DIR_SRC_CORE		:= $(DIR_SRC)$(SEP)core
DIR_SRC_GAME		:= $(DIR_SRC)$(SEP)game

DIR_INC				:= include
DIR_INC_CORE		:= $(DIR_INC)$(SEP)core
DIR_INC_GAME		:= $(DIR_INC)$(SEP)game

DIR_BLD				:= build

DIR_BLD_OBJ			:= $(DIR_BLD)$(SEP)obj
DIR_BLD_OBJ_CORE	:= $(DIR_BLD_OBJ)$(SEP)core
DIR_BLD_OBJ_GAME	:= $(DIR_BLD_OBJ)$(SEP)game

DIR_BLD_LIB			:= $(DIR_BLD)$(SEP)lib
DIR_BLD_LIB_CORE	:= $(DIR_BLD_LIB)$(SEP)core

DIR_BIN				:= bin

# ------------------------------------------------------------
# SOURCES
#

MAIN_SRC	:= $(DIR_SRC)$(SEP)main.cpp
CORE_SRCS	:= $(wildcard $(DIR_SRC_CORE)$(SEP)*.cpp)
GAME_SRCS	:= $(wildcard $(DIR_SRC_GAME)$(SEP)*.cpp)

# ------------------------------------------------------------
# OBJECTS
#

MAIN_OBJ	:= $(MAIN_SRC:$(DIR_SRC)%.cpp=$(DIR_BLD_OBJ)%.o)
CORE_OBJS	:= $(CORE_SRCS:$(DIR_SRC_CORE)$(SEP)%.cpp=$(DIR_BLD_OBJ_CORE)$(SEP)%.o)
GAME_OBJS	:= $(GAME_SRCS:$(DIR_SRC_GAME)$(SEP)%.cpp=$(DIR_BLD_OBJ_GAME)$(SEP)%.o)

# ------------------------------------------------------------
# DEPENDENCIES
#

CXXFLAGS 	+= -MMD -MP
CORE_DEPS	:= $(CORE_OBJS:.o=.d)
GAME_DEPS	:= $(GAME_OBJS:.o=.d)

# ------------------------------------------------------------
# LIBRARIES
#

CORE_LIB_NAME	:= core
CORE_LIB		:= $(DIR_BLD_LIB_CORE)$(SEP)lib$(CORE_LIB_NAME)$(LIB_EXT)

# ------------------------------------------------------------
# TARGET
#

TARGET	:= $(DIR_BIN)$(SEP)$(APP_NAME)$(EXE_EXT)

# ------------------------------------------------------------
# RECIPES
#

PHONY :=

PHONY += all
all: $(TARGET)

PHONY += run
run: $(TARGET)
	@$(RUN)

PHONY += clean
clean:
	@$(RMDIR) $(DIR_BLD) $(DIR_BIN)

PHONY += rebuild
rebuild: clean all

PHONY += help
help:
	@echo "Options you can set:"
	@echo ""
	@echo "APP_NAME"
	@echo "$(APP_NAME) (default)"
	@echo ""
	@echo "BUILD_MODE"
	@echo "  debug (default)"
	@echo "  release"
	@echo ""
	@echo "HOST_OS      Which system the target is built for"
	@echo "  Your machine's OS (default)"
	@echo "  Your OS of choice (e.g. linux, windows)"
	@echo ""
	@echo "HOST_ARCH    Which CPU architecture the target is built for"
	@echo "  Your machine's architecture (default)"
	@echo "  Your architecture of choice (e.g. arm64, amd64)"

# ------------------------------------------------------------
# BUILD TARGETS
#

$(TARGET): $(CORE_LIB) $(GAME_OBJS) $(MAIN_OBJ)
	@$(MKDIR) $(@D)
	$(CXX) $(CXXFLAGS) $(MAIN_OBJ) $(GAME_OBJS) $(LDFLAGS) -o $(TARGET)

$(MAIN_OBJ): $(MAIN_SRC)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(DIR_BLD_OBJ_GAME)$(SEP)%.o: $(DIR_SRC_GAME)$(SEP)%.cpp
	@$(MKDIR) $(@D)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(CORE_LIB): $(CORE_OBJS)
	@$(MKDIR) $(@D)
	ar rsc $@ $^

$(DIR_BLD_OBJ_CORE)$(SEP)%.o: $(DIR_SRC_CORE)$(SEP)%.cpp
	@$(MKDIR) $(@D)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

# ------------------------------------------------------------
#

.PHONY: $(PHONY)
-include $(CORE_DEPS) $(GAME_DEPS)