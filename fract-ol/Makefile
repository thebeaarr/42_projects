CC			= cc
CFLAGS		= -Wall -Wextra -Werror -std=gnu17 -O3 -march=native

SRC_DIR		= srcs
OBJ_DIR		= obj
INC_DIR		= includes
MLX_DIR		= minilibx-linux
MLX			= $(MLX_DIR)/libmlx.a

NAME		= fractol
SRC_FILES	= main.c parse_args.c parse_number.c utils.c formulas.c color.c \
			  render.c hud.c view.c keyboard.c mouse.c
OBJ_FILES	= $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.c=.o))
HEADER		= $(INC_DIR)/fractol.h

LIBS		= -L$(MLX_DIR) -lmlx -lX11 -lXext -lm

all: $(NAME)

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADER) | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@

$(MLX):
	@$(MAKE) -s -C $(MLX_DIR) CC="cc -std=gnu17" > /dev/null 2>&1

$(NAME): $(MLX) $(OBJ_FILES)
	@$(CC) $(CFLAGS) $(OBJ_FILES) -o $(NAME) $(LIBS)
	@echo "✅ Build successful! Run './$(NAME)' to start."

clean:
	@rm -rf $(OBJ_DIR)
	@echo "🧹 Cleaning object files..."

fclean: clean
	@echo "🚨 Removing executable $(NAME)..."
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
