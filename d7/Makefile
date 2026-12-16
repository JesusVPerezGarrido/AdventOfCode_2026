NAME	:=	LavaFlows

CC		:=	c++
CFLAGS	:=	-Wall -Werror -Wextra -std=c++98 -O0 -ggdb3

FILES	:=	main.cpp

SRCS	:=	$(addprefix src/, $(FILES))

OBJS	:=	$(addprefix obj/, $(FILES:.cpp=.o))

all: ${NAME}

obj:
	@mkdir -p obj

${NAME}: ${OBJS}
	@echo "Creating: $(NAME)"
	@$(CC) ${OBJS} -o ${NAME} 

obj/%.o: src/%.cpp | obj
	@echo "Compiling: $(notdir $<)"
	@$(CC) $(CFLAGS) $(INCS) -c $< -o $@

test: ${NAME}
	for test in tests/*; do ./$(NAME) "$$test"; done

run: ${NAME}
	./$(NAME) input

clean:
	@echo "Removing: $(NAME:.a=) object files"
	@rm -rf obj

fclean: clean
	@echo "Removing: $(NAME)"
	@rm -f ${NAME}

re: fclean all

.PHONY: all clean fclean re obj test
