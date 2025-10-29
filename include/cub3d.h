/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:43:04 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/29 07:16:29 by jorbarro         ###   ########.fr       */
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
# include "../src/libft/libft.h"
# include "../minilibx-linux/mlx.h"

# define MAP_ARGS 6
# define SPRITE_SIZE 128
# define BUFFER_SIZE 10240

# define H_RES 1920
# define V_RES 1080
# define W_NAME "joe"

# define H_MINIMAP 168
# define V_MINIMAP 168
# define MINIMAP_PIXEL 8
# define MINIMAP_WHITE 0xFFFFFF
# define MINIMAP_RED 0xFF0000
# define MINIMAP_DARK_GREY 0x404040

//	Auxiliary struct for minimap calculations
typedef struct minimap
{
	int				map_x;
	int				map_y;
	int				screen_x;
	int				screen_y;
} t_minimap;

typedef struct camera
{
	double			plane_x;
	double			plane_y;
} t_camera;

typedef struct player
{
	double				x;
	double				y;
	double				dir_x;
	double				dir_y;
	char			orientation;

	t_camera		camera;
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
	
	char			*no_texture;	// Ruta al archivo .xpm (string)
	char			*so_texture;	// Ruta al archivo .xpm (string)
	char			*we_texture;	// Ruta al archivo .xpm (string)
	char			*ea_texture;	// Ruta al archivo .xpm (string)
	
	void			*no_img;		// Imagen cargada en memoria (puntero MLX)
	void			*so_img;		// Imagen cargada en memoria (puntero MLX)
	void			*we_img;		// Imagen cargada en memoria (puntero MLX)
	void			*ea_img;		// Imagen cargada en memoria (puntero MLX)
	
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
void	draw_minimap_pixel(t_data *data, int screen_x, int screen_y);
void	draw_pixel(t_data *data, int x, int y, int color);

//	MLX FUNCTIONS

int		init_mlx(t_data *data);
int		key_hook(int keycode, t_data *data);

//	PARSE FUNCTIONS

int		get_map(t_data *data, char **file);
int		flood_fill(t_data *data, int y, int x);
int		validate_input(t_data *data, char *filename);

//	PLAYER FUNCTIONS

void	init_player(t_player *player);
void	move_forward(t_data *data);
void	move_backward(t_data *data);
void	move_left(t_data *data);
void	move_right(t_data *data);
void	rotate_left(t_data *data);
void	rotate_right(t_data *data);

//	MANAGEMENT FUNCTIONS

void	free_mtrx(char	**mtrx);
void	init_data(t_data *data);
int		load_textures(t_data *data);
void	destroy_textures(t_data *data);
int		close_protocol(t_data *data);

#endif
