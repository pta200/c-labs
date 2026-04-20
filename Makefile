# the compiler: gcc for C program, define as g++ for C++
CC = gcc

# compiler flags:
#  -g    adds debugging information to the executable file
#  -Wall turns on most, but not all, compiler warnings
CFLAGS  = -g -Wall -Wextra -Wpedantic

# define any libraries to link into executable:
#   if I want to link in libraries (libx.so or libx.a) I use the -llibname 
#   option, something like (this will link in libmylib.so and libm.so:
LIBS = -luuid

# additioanl src files
SRCS = lablib.c

# the build target executable:
TARGET = $(MAIN_FILE)

all: clean $(TARGET)

$(TARGET): src/$(TARGET).c
	$(CC) $(CFLAGS) -o $(TARGET) src/$(TARGET).c src/$(SRCS) $(LIBS)


clean:
	$(RM) $(TARGET)

