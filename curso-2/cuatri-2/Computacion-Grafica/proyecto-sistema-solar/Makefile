CXX      = g++
# El -g es VITAL para que el F5 funcione
CXXFLAGS = -std=c++17 -Wall -g -Iinclude 
LDFLAGS  = -lglfw -lGL -ldl

TARGET   = app
MAIN_SRC = $(wildcard src/*.cpp)
GLAD_SRC = src/glad.c

all: $(TARGET)

$(TARGET):
	$(CXX) $(CXXFLAGS) $(MAIN_SRC) $(GLAD_SRC) -o $(TARGET) $(LDFLAGS)

cleanall:
	rm -f $(TARGET)
