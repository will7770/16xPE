CC = gcc
CFLAGS = -municode -Wall -g
SRC = $(wildcard src/*.c)
TARGET = bin/16xPE.exe

all: $(TARGET)

$(TARGET): $(SRC)
	@if not exist bin mkdir bin
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

.PHONY: clean # run
clean:
	@if exist bin\16xPE.exe del /Q bin\16xPE.exe

# run: all
# 	$(TARGET)
