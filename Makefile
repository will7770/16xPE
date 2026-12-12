CC := gcc
BASE_CFLAGS := -municode -Wall
SRC := $(wildcard src/*.c)


MODE ?= debug

ifeq ($(MODE), release)
	CFLAGS := $(BASE_CFLAGS) -O2
	OUT_DIR := bin\release
else
	CFLAGS := $(BASE_CFLAGS) -g -O0
	OUT_DIR := bin\debug
endif

TARGET := $(OUT_DIR)\16xPE.exe

.PHONY: all debug release run clean

all: $(TARGET)


debug:
	@$(MAKE) MODE=debug --no-print-directory

release:
	@$(MAKE) MODE=release --no-print-directory

$(TARGET): $(SRC)
	@if not exist $(OUT_DIR) mkdir $(OUT_DIR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	$(TARGET)

clean:
	@if exist bin rmdir /S /Q bin
