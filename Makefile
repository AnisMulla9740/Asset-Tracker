# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Source files and output
OBJS = main.o asset_tracker.o
TARGET = asset_tracker_app.exe

# Default target
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile main.c
main.o: main.c asset_tracker.h
	$(CC) $(CFLAGS) -c main.c

# Compile asset_tracker.c
asset_tracker.o: asset_tracker.c asset_tracker.h
	$(CC) $(CFLAGS) -c asset_tracker.c

# Clean object and binary files
clean:
	del /Q *.o *.exe 2>nul || rm -f *.o *.exe
