# Makefile for webserv (C++98)
NAME = webserv
SRC = $(shell find src -name '*.cpp')
OBJ = $(SRC:.cpp=.o)
INCLUDES = -Iincludes
CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 $(INCLUDES)

.PHONY: all clean fclean re NAME

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)

fclean: clean
	@rm -f $(NAME)

re: fclean all
