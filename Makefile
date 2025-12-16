# COLORS
GREEN   := \033[1;32m
RED     := \033[1;31m
MAGENTA := \033[1;35m
BLUE	:= \033[1;34m
FLASH   := \033[1;33;5m
NEGRITA := \033[1m
NC      := \033[0m

NAME		=	cub3D

CC			=	cc
CFLAGS		=	-Wall -Wextra -Werror -I./include -I./minilibx-linux -I./src/libft -O3 #-fsanitize=address -g 
LDFLAGS		=	-lm -L./minilibx-linux -lmlx -lXext -lX11 src/libft/libft.a

SRC_DIR		=	src
OBJ_DIR		=	obj

SRCS		=	$(SRC_DIR)/main.c \
				${SRC_DIR}/parsing/parser.c \
				${SRC_DIR}/parsing/flood_fill.c \
				${SRC_DIR}/parsing/parser_map.c \
				${SRC_DIR}/parsing/parser_walls.c \
				${SRC_DIR}/parsing/parser_doors.c \
				${SRC_DIR}/parsing/parser_utils.c \
				${SRC_DIR}/graphics/fyou.c \
				${SRC_DIR}/graphics/minimap.c \
				${SRC_DIR}/graphics/textures.c \
				${SRC_DIR}/graphics/raycaster.c \
				${SRC_DIR}/graphics/fyou_utils.c \
				${SRC_DIR}/graphics/draw_image.c \
				${SRC_DIR}/graphics/draw_loop.c \
				${SRC_DIR}/graphics/start_screen.c \
				${SRC_DIR}/graphics/steering_wheel.c \
				${SRC_DIR}/graphics/raycaster_utils.c \
				${SRC_DIR}/graphics/steering_wheel_help.c \
				${SRC_DIR}/utils/utils_1.c \
				${SRC_DIR}/utils/utils_2.c \
				${SRC_DIR}/utils/ft_printer.c \
				${SRC_DIR}/utils/ft_counter.c \
				${SRC_DIR}/utils/texture_list.c \
				${SRC_DIR}/utils/utils_counters.c \
				${SRC_DIR}/utils/utils_textures.c \
				${SRC_DIR}/utils/utils_textures_2.c \
				${SRC_DIR}/player/mouse_move.c \
				${SRC_DIR}/player/player_rotation.c \
				${SRC_DIR}/player/player_movement.c \
				${SRC_DIR}/player/door_interaction.c \
				${SRC_DIR}/player/player_movement_2.c \

OBJS		=	$(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME):	$(OBJS) minilibx-linux/libmlx.a src/libft/libft.a
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME) $(LDFLAGS)
	@echo "$(GREEN) [COMPILED SUCCESSFULLY]$(NC)"

$(OBJ_DIR)/%.o:	$(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -rf $(OBJ_DIR)
	@make -C minilibx-linux clean
	@make -C src/libft clean
	@echo "$(GREEN) Clean done$(NC)"

fclean: clean
	@rm -f $(NAME)

re: fclean all

minilibx-linux/libmlx.a:
	@make -C minilibx-linux

src/libft/libft.a:
	@make -C src/libft

.PHONY: all clean fclean re
