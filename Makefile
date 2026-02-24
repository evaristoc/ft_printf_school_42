NAME	=	libftprintf.a
LIBFT_F	=	libft
CC		=	cc
FLAGS	=	-Wall -Werror -Wextra
DEB		= -ggdb
INCLUDE	=	-I.
LIBFTLIB	= libft.a
SRC		= 	ft_printf helpers \
			handler_char handler_str \
			handler_ptr handler_dec \
			handler_int handler_uns \
			handler_hex handler_hex_up \
			handler_literal

SRCC	=	$(patsubst %,%.c, $(SRC))
OBJ	=	$(patsubst %.c,%.o, $(SRCC))
TEST_PATH	= ./unit_tests
TEST_SRC	=	testsuite.c
TEST_SRC	=	simpletest.c
TEST_SRCC	=	$(TEST_PATH)/$(TEST_SRC)
GREEN			= 	\033[0;32m
GREY			= 	\033[0;90m
# RED				= 	\033[0;31m
RESET			= 	\033[0m

all	:	libft $(NAME)

$(NAME)	:	$(OBJ)
			@echo "$(GREY)$(NAME):$(RESET)Making ar file..."
			cp $(LIBFT_F)/$(LIBFTLIB) $(NAME)
			ar -rcs $(NAME) $(OBJ)
			ranlib $(NAME)
			@echo "$(GREY)$(NAME): $(GREEN)ar file created successfully$(RESET)"

libft	:
			$(MAKE) -C libft

#removing the -c from compilation which means "no linking"
%.o			: %.c
			@echo "$(GREY)$(NAME):$(RESET) running the following compiler instruction: $(CC) $(CFLAGS) -c $< -o $(INCLUDE)"
			$(CC) -c $(FLAGS) $(DEB) $< -o $@ $(INCLUDE)
			@echo "$(GREY)$(NAME): $(GREEN)Objects images created successfully$(RESET)"

clean	:
			$(MAKE) -C libft clean
			@echo "$(GREY)$(NAME):$(RESET) Cleaning object files..."
			rm -f $(OBJ)
			@echo "$(GREY)$(NAME): $(GREEN)objects removed successfully$(RESET)"

fclean	:	clean
			$(MAKE) -C libft fclean
			@echo "$(GREY)$(NAME):$(RESET) Cleaning ar file..."
			rm -f $(NAME)
			@echo "$(GREY)Libft: $(GREEN)$(NAME) was removed successfully$(RESET)"

re		:	fclean all

test	:	clean_test
			$(CC) $(DEB) $(TEST_PATH)/$(TEST_SRC) -o $(TEST_PATH)/$(patsubst %.c,%.out, $(TEST_SRC)) -L. -lftprintf

clean_test	:	
			rm -f $(TEST_PATH)/*.out

.PHONY	:	all clean fclean re libft test clean_test

#cc -ggdb unit_tests/simpletest.c -o unit_tests/simpletest.out -Iinclude -L. -lftprintf -Llibft -lft