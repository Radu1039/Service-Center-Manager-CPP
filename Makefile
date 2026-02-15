CC = g++

CFLAGS = -std=c++14 -Wall -Isrc

TARGET = serviceapp.exe

SRCS = main.cpp $(wildcard src/*.cpp)

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	if exist $(TARGET) del /Q $(TARGET)