/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:43:04 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/23 01:10:56 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <math.h>
# include <fcntl.h>
# include <stdio.h>
# include <ctype.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <X11/keysym.h>
# include <../src/libft/libft.h>
# include <../minilibx-linux/mlx.h>

# define MAP_ARGS 6
# define SPRITE_SIZE 128
# define BUFFER_SIZE 10240

# define H_RES 1920
# define V_RES 1080
# define W_NAME "joe"

# define H_MINIMAP 300
# define V_MINIMAP 300

typedef struct player
{
	int				x;
	int				y;
	char			orientation;
} t_player;

typedef struct map
{
	char			**grid;
	int				width;
	int				height;
} t_map;

typedef struct config
{
	char			**file;
	
	char			*no_texture;
	char			*so_texture;
	char			*we_texture;
	char			*ea_texture;
	int				f_color;
	int				c_color;
} t_config;

typedef struct data
{
	void			*mlx;
	void			*window;
	
	void			*img;
	char			*addr;
	int				bits_per_pixel;
	int				line_length;
	int				endian;

	struct timeval	start_time;
	char			*fps_count;
	t_config		config;
	t_player		player;
	t_map			map;

} t_data;

//	GRAPHIC FUNCTIONS

void	draw_image(t_data *data);
void	draw_minimap(t_data *data);
void	draw_pixel(t_data *data, int x, int y, int color);

//	MLX FUNCTIONS

int		init_mlx(t_data *data);
int		key_hook(int keycode, t_data *data);

//	PARSE FUNCTIONS

int		get_map(t_data *data, char **file);
int		validate_input(t_data *data, char *filename);
int		flood_fill(t_data *data, int y, int x);

//	MANAGEMENT FUNCTIONS

void	free_mtrx(char	**mtrx);
int		load_textures(t_data *data);
int		close_protocol(t_data *data);

#endif
