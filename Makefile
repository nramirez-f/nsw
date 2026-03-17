SRCS = src/main.cpp
OBJS = $(patsubst src/%.cpp, build/%.o, $(SRCS))
NAME = nsw.exe

CXX = g++

CXXFLAGS = -O3 -Wall -Wextra -std=c++17 -fopenmp\
           $(shell nc-config --cflags)

LDFLAGS  = $(shell nc-config --libs)

all: $(NAME)

$(NAME): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) -o $@ $(OBJS) $(LDFLAGS)

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJS)
	@rm -rf build

fclean: clean
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
