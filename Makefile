NAME		= cub3D

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I./include #-I./minilibx-linux -fsanitize=address -g -O3
LDFLAGS		= #-lm -L./minilibx-linux -lmlx -lXext -lX11 -lmlx_Linux -lXext -lX11

SRC_DIR		= src
OBJ_DIR		= obj

SRCS		= $(SRC_DIR)/main.c \

OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS) #minilibx
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

minilibx:
	@make -C minilibx-linux

.PHONY: all clean fclean re minilibx
