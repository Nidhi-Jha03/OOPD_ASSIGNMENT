CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
SRCS = main.cpp syscall_wrapper.cpp brk_alloc.cpp util_funcs.cpp mystring.cpp author.cpp publication.cpp bibliography.cpp parser.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = bibparser_custom

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp %.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
