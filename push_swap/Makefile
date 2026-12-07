NAME		= push_swap
BONUS		= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iincludes
HEADER		= includes/push_swap.h
OBJ_DIR		= obj

# Code used by both programs: parsing, the stack and its four moves
SHARED		= srcs/shared/parse.c \
			  srcs/shared/array_utils.c \
			  srcs/shared/stack.c \
			  srcs/shared/stack_ops.c \
			  srcs/shared/errors.c

SRCS		= $(SHARED) \
			  srcs/push_swap/push_swap.c \
			  srcs/push_swap/ops_swap_push.c \
			  srcs/push_swap/ops_rotate.c \
			  srcs/push_swap/sort_small.c \
			  srcs/push_swap/sort_utils.c \
			  srcs/push_swap/sort_big.c \
			  srcs/push_swap/sort_big_to_b.c \
			  srcs/push_swap/sort_big_to_a.c

SRCS_BONUS	= $(SHARED) \
			  srcs/checker/checker.c \
			  get_next_line/get_next_line.c \
			  get_next_line/get_next_line_utils.c

OBJS		= $(SRCS:%.c=$(OBJ_DIR)/%.o)
OBJS_BONUS	= $(SRCS_BONUS:%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

bonus: $(BONUS)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

$(BONUS): $(OBJS_BONUS)
	$(CC) $(CFLAGS) $(OBJS_BONUS) -o $@

$(OBJ_DIR)/%.o: %.c $(HEADER) get_next_line/get_next_line.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
