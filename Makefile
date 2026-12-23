CXX := c++
SDL_DIR := $(HOME)/playground/ThirdParty/SDL3

CXXFLAGS := -std=c++17 -Wall -Wextra -I$(SDL_DIR)/include -MMD -MP
LDLIBS := $(SDL_DIR)/build/libSDL3.a
LDLIBS += -Wl,-framework,Cocoa
LDLIBS += -Wl,-framework,CoreVideo
LDLIBS += -Wl,-framework,CoreMedia
LDLIBS += -Wl,-framework,IOKit
LDLIBS += -Wl,-framework,CoreAudio
LDLIBS += -Wl,-framework,AudioToolbox
LDLIBS += -Wl,-framework,CoreMedia
LDLIBS += -Wl,-framework,AVFoundation
LDLIBS += -Wl,-framework,Foundation
LDLIBS += -Wl,-framework,GameController
LDLIBS += -Wl,-framework,Metal
LDLIBS += -Wl,-framework,QuartzCore
LDLIBS += -Wl,-framework,Carbon
LDLIBS += -Wl,-framework,ForceFeedback
LDLIBS += -Wl,-weak_framework,UniformTypeIdentifiers
LDLIBS += -Wl,-weak_framework,CoreHaptics

LDLIBS += -lpthread -lm

SRC := $(wildcard src/*.cpp)
OBJ := $(SRC:src/%.cpp=build/%.o)
TARGET := build/app 

$(TARGET): $(OBJ)
	$(CXX) $^ $(LDLIBS) -o $@

build/%.o: src/%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@


.PHONY: all run clean rebuild

all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

rebuild:
	$(MAKE) clean
	$(MAKE) all

-include $(OBJ:.o=.d)