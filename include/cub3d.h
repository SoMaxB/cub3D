/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:43:04 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/11 15:22:46 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../minilibx-linux/mlx.h"
# include "../src/libft/libft.h"
# include <X11/keysym.h>
# include <ctype.h>
# include <fcntl.h>
# include <math.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

# define MAP_ARGS 6
# define SPRITE_SIZE 128
# define BUFFER_SIZE 10240

# ifndef FOV
#  define FOV 0.70
# endif

//	Window constants

# define H_RES 1920
# define V_RES 1080
# define W_NAME "joe"

// Game states

# define STATE_START_SCREEN 0
# define STATE_COUNTDOWN 1
# define STATE_PLAYING 2

//	Kart sprite framestruct

# define KART_FRAME_STRAIGHT 0
# define KART_FRAME_LEFT 1
# define KART_FRAME_RIGHT 2
# define KART_FRAMES 3

//	Chroma key color

# define CHROMA_KEY 0x00FF00

//	Minimap constants

# define H_MINIMAP 168
# define V_MINIMAP 168
# define MINIMAP_PIXEL 10
# define MINIMAP_WHITE 0xFFFFFF
# define MINIMAP_RED 0xFF0000
# define MINIMAP_DARK_GREY 0x404040

//	Movement and rotation constants

# define MOVE_SPEED 0.09
# define ROT_SPEED 0.03
# define COLLISION_MARGIN 0.3
# define MOUSE_SENSITITY 0.002

//	Auxiliary struct for minimap calculations

typedef struct minimap
{
	int				map_x;
	int				map_y;
	int				screen_x;
	int				screen_y;
}					t_minimap;

typedef struct s_kart
{
	void	*frames[KART_FRAMES];		// Array de imágenes (recto, izq, der)
	char	*frame_addr[KART_FRAMES];	// Direcciones de datos
	int		width;						// Ancho de la imagen
	int		height;						// Alto de la imagen
	int		current_frame;				// Frame actual a mostrar
	int		pos_x;						// Posición X en pantalla
	int		pos_y;						// Posición Y en pantalla
}	t_kart;

typedef struct s_raycast
{
	double			camera_x;
	double			ray_dir_x;
	double			ray_dir_y;
	int				map_x;
	int				map_y;
	double			delta_dist_x;
	double			delta_dist_y;
	int				step_x;
	int				step_y;
	double			side_dist_x;
	double			side_dist_y;
	int				hit;
	int				side;
	double			perp_wall_dist;
	int				line_height;
	int				draw_start;
	int				draw_end;
	int				intensity;
	int				color;
	double wall_x;  // Posición exacta donde golpea el rayo
	int tex_x;      // Coordenada X en la textura
	double step;    // Cuánto avanzar en textura por píxel
	double tex_pos; // Posición actual en textura (Y)
}					t_raycast;

typedef struct camera
{
	double			plane_x;
	double			plane_y;
}					t_camera;

typedef struct player
{
	int				x;
	int				y;
	double			pos_x;
	double			pos_y;
	double			dir_x;
	double			dir_y;
	char			orientation;

	t_camera		camera;
}					t_player;

typedef struct s_keys
{
	int				w;
	int				a;
	int				s;
	int				d;
	int				left;
	int				right;
}					t_keys;

typedef struct map
{
	char			**grid;
	int				width;
	int				height;
}					t_map;

typedef struct config
{
	char			**file;

	char *no_texture; // Ruta al archivo .xpm (string)
	char *so_texture; // Ruta al archivo .xpm (string)
	char *we_texture; // Ruta al archivo .xpm (string)
	char *ea_texture; // Ruta al archivo .xpm (string)

	void *no_img; // Imagen cargada en memoria (puntero MLX)
	void *so_img; // Imagen cargada en memoria (puntero MLX)
	void *we_img; // Imagen cargada en memoria (puntero MLX)
	void *ea_img; // Imagen cargada en memoria (puntero MLX)

	int				f_color;
	int				c_color;
	char *no_addr; // Dirección de datos de textura NORTE
	char *so_addr; // Dirección de datos de textura SUR
	char *ea_addr; // Dirección de datos de textura ESTE
	char *we_addr; // Dirección de datos de textura OESTE

	int tex_width;    // Ancho de textura (debería ser SPRITE_SIZE)
	int tex_height;   // Alto de textura (debería ser SPRITE_SIZE)
	int tex_bpp;      // Bits por píxel
	int tex_line_len; // Longitud de línea
	int tex_endian;   // Endianness
}					t_config;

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
	t_raycast		rc;
	t_keys			keys;

	int				game_state;
	int				countdown;
	double			countdown_timer;

	t_kart			kart;
}					t_data;

// SCREEN FUNCTIONS
void				draw_start_screen(t_data *data);
void				draw_countdown_screen(t_data *data);

//	GRAPHIC FUNCTIONS

int					draw_loop(t_data *data);
void				draw_image(t_data *data);
void				render_frame(t_data *data);
char				*select_texture(t_data *data);
void				calculate_tex_x(t_data *data);
void				calculate_wall_x(t_data *data);
void				init_step_and_side_dist(t_data *data);
void				draw_pixel(t_data *data, int x, int y, int color);
void				init_ray_direction_and_delta(t_data *data, int x);
void				draw_minimap_pixel(t_data *data, int screen_x,
						int screen_y);
int					get_texture_pixel(char *tex_addr, int tex_line_len, int x,
						int y);

//	MLX FUNCTIONS

int					init_mlx(t_data *data);
int					init_raycaster(t_data *data);
int					key_hook(int keycode, t_data *data);

//	PARSE FUNCTIONS

int					check_walls(t_data *data);
int					get_map(t_data *data, char **file);
int					flood_fill(t_data *data, int y, int x);
int					validate_input(t_data *data, char *filename);

//	PLAYER MOVEMENT FUNCTIONS

void				move_left(t_data *data);
void				move_right(t_data *data);
void				move_forward(t_data *data);
void				move_backward(t_data *data);
void				process_movement(t_data *data);
int					is_walkable(t_data *data, double x, double y);

//	PLAYER ROTATION FUNCTIONS

void				rotate_left(t_data *data);
void				rotate_right(t_data *data);
void				rotate_player(t_data *data, double angle);
int					mouse_move(int x, int y, t_data *data);

//	KART SPRITE FUNCTIONS

int					load_kart_sprites(t_data *data);
void				draw_kart_sprite(t_data *data);
void				update_kart_frame(t_data *data);
void				destroy_kart_sprites(t_data *data);

//	MANAGEMENT FUNCTIONS

void				free_mtrx(char **mtrx);
void				init_data(t_data *data);
int					load_textures(t_data *data);
int					close_protocol(t_data *data);
void				destroy_textures(t_data *data);

#endif
