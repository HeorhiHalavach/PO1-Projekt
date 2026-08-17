CXX = g++
TARGET = student_assistant
SRC = $(wildcard src/*.cpp) $(wildcard src/*/*.cpp)

ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe

    WX_DIR = C:/
    WX_LIB_DIR = $(WX_DIR)/lib/gcc_lib

    CXXFLAGS = -I$(WX_DIR)/include -I$(WX_LIB_DIR)/mswu -D__WXMSW__ -D_UNICODE -Wall -std=c++17

    LDFLAGS = -L$(WX_LIB_DIR) \
              -lwxmsw32u \
              -lwxtiff -lwxjpeg -lwxpng -lwxzlib -lwxregexu -lwxexpat \
              -lkernel32 -luser32 -lgdi32 -lcomdlg32 -lwinspool -lwinmm \
              -lshell32 -lshlwapi -lcomctl32 -lole32 -loleaut32 -luuid \
              -lrpcrt4 -ladvapi32 -lversion -lwsock32 -lwininet \
              -luxtheme -loleacc

    CLEAN_CMD = del /Q
else
    CXXFLAGS = `wx-config --cxxflags` -Wall -std=c++17
    LDFLAGS = `wx-config --libs`

    CLEAN_CMD = rm -f
endif

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(SRC) -o $(TARGET) $(CXXFLAGS) $(LDFLAGS)

clean:
	$(CLEAN_CMD) $(TARGET)