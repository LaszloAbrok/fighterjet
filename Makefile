CXX	:= g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -g -O0 -MMD -MP
LDFLAGS :=
LDLIBS := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

TARGET := fighterjet
SRCDIR	:= src
OBJDIR := build

SRCS := $(wildcard $(SRCDIR)/*.cpp)
OBJS := $(SRCS:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
DEPS := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@  $(LDLIBS)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp	|	$(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $@
run: $(TARGET)
	./$(TARGET) resources/levels/level_test.csv


clean:
	rm -rf $(OBJDIR) $(TARGET)

-include $(DEPS)

.PHONY: all run clean