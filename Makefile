CXX      := g++
CPPFLAGS := -isystem $(HOME)/header_trees/gtest -Iinclude
CXXFLAGS := -std=c++17 -Wall -Wextra -pthread -g
LDFLAGS  := -pthread
LDLIBS   := -L$(HOME)/libs/gtest -lgtest_main -lgtest

#исходники для мейна
MAIN_TARGET := build/bin/main
MAIN_SRCS := src/main.cpp
MAIN_OBJS := $(addprefix build/obj/, $(notdir $(MAIN_SRCS:.cpp=.o)))

#исходники для тестов
TEST_TARGET := build/bin/test_csr
TEST_SRCS   := test/test_csr.cpp
TEST_OBJS   := $(addprefix build/obj/, $(notdir $(TEST_SRCS:.cpp=.o)))

.PHONY: all main tests clean cleanobjs

all: $(MAIN_TARGET) $(TEST_TARGET)

#правило для мейна
main: $(MAIN_TARGET)

#компоновка мейна
$(MAIN_TARGET): $(MAIN_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ 

#правило для тестов
tests: $(TEST_TARGET)
	./$(TEST_TARGET) #автозапуск

#компоновка тестов
$(TEST_TARGET): $(TEST_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

#компиляция любого .cpp в .o
build/obj/%.o: src/%.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<

build/obj/%.o: test/%.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<


clean:
	rm -f $(MAIN_OBJS) $(MAIN_TARGET) $(TEST_TARGET) $(TEST_OBJS)

cleanobjs:
	rm -f $(MAIN_OBJS) $(TEST_OBJS)
