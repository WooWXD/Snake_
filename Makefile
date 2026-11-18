CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
LDLIBS    = -lsfml-graphics -lsfml-window -lsfml-system

SRCS = main.cpp snake.cpp apple.cpp map.cpp
OBJS = $(SRCS:.cpp=.o)

snake: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.cpp snake.h apple.h map.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: snake
	./snake

clean:
	rm -f $(OBJS) snake

.PHONY: run clean
