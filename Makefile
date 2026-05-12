# ──────────────────────────────────────────────────────────
#  CVM++ Makefile  (alternative to CMake)
#  Usage:
#    make          →  build ./cvm
#    make clean    →  remove build artefacts
#    make run      →  build and run the placeholder main
# ──────────────────────────────────────────────────────────

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
TARGET   := cvm
SRCDIR   := src
SRCS     := $(wildcard $(SRCDIR)/*.cpp)
OBJS     := $(SRCS:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -I$(SRCDIR) -c $< -o $@

clean:
	del /Q $(SRCDIR)\*.o $(TARGET).exe 2>nul || rm -f $(SRCDIR)/*.o $(TARGET)

run: all
	./$(TARGET)
