# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/01/01 00:00:00 by cub3d             #+#    #+#              #
#    Updated: 2025/10/12 01:38:43 by labia-fe         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= cub3D

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -I./includes -I./minilibx-linux -fsanitize=address -g
LDFLAGS		= -lm -L./minilibx-linux -lmlx -lXext -lX11 -lmlx_Linux -lXext -lX11

SRC_DIR		= src
OBJ_DIR		= obj

SRCS		= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/parsing/parsing.c \
			  $(SRC_DIR)/parsing/parse_textures.c \
			  $(SRC_DIR)/parsing/parse_map.c \
			  $(SRC_DIR)/map/map.c \
			  $(SRC_DIR)/player/player.c \
			  $(SRC_DIR)/game_loop/game_loop.c \
			  $(SRC_DIR)/raycast/raycast.c \
			  $(SRC_DIR)/render/render.c \
			  $(SRC_DIR)/graphics/graphics.c \
			  $(SRC_DIR)/events/events.c \
			  $(SRC_DIR)/textures/textures.c \
			  $(SRC_DIR)/utils/utils.c

OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): minilibx $(OBJS)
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
