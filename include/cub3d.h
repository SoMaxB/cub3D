/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:43:04 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/10 16:12:31 by labia-fe         ###   ########.fr       */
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
# define BUFFER_SIZE 102400

# ifndef FOV
#  define FOV 0.70
# endif

# define ANIM_SPEED 80

//	Window constants

# define H_RES 1920
# define V_RES 1080
# define W_NAME "cub3d"

// Game states

# define STATE_START_SCREEN 0
# define STATE_COUNTDOWN 1
# define STATE_PLAYING 2

//	Steering wheel frame constants

# define WHEEL_FRAME_LEFT 0
# define WHEEL_FRAME_STRAIGHT 1
# define WHEEL_FRAME_RIGHT 2
# define WHEEL_FRAMES 3

//	Chroma key color

# define CHROMA_KEY 0x00FF00

//	Minimap constants

# define H_MINIMAP 200
# define V_MINIMAP 200
# define MINIMAP_PIXEL 5
# define MINIMAP_WHITE 0xFFFFFF
# define MINIMAP_RED 0xFF0000
# define MINIMAP_DARK_GREY 0x404040

//	Movement and rotation constants

# define MOVE_SPEED 0.03
# define ROT_SPEED 0.015
# define COLLISION_MARGIN 0.3
# define MOUSE_SENSITITY 0.002

//	Momentum / acceleration constants
//	MOVE_ACCEL: amount of velocity added per frame while input is pressed
//	FRICTION: multiplier applied to velocity when no input (0..1), lower = more drag
//	MAX_SPEED: maximum player linear speed (world units per frame)
# define MOVE_ACCEL 0.003
# define FRICTION 0.98
# define MAX_SPEED 0.25

//	Sprite animation structure
typedef struct s_texture_node
{
	char					*path;
	void					*img;
	char					*addr;
	struct s_texture_node	*next;
}	t_texture_node;

//	Auxiliary struct for minimap calculations
typedef struct minimap
{
	int				map_x;
	int				map_y;
	int				screen_x;
	int				screen_y;
}					t_minimap;

typedef struct s_door
{
	int				x;					// Posicion en el mapa 
	int				y;
	int				is_open;			// 0 = cerrada, 1 = abierta
	float			open_progress;		// para animación (0.0 a 1.0)
}	t_door;

typedef struct s_wheel
{
	void					*frames[WHEEL_FRAMES];
	char					*frame_addr[WHEEL_FRAMES];
	int						width;
	int						height;
	int						current_frame;
	int						pos_x;
	int						pos_y;
	int						bpp;
	int						line_len;
	int						endian;
}							t_wheel;

typedef struct s_fyou
{
	void			*img;
	char			*addr;
	int				width;
	int				height;
	int				bpp;
	int				line_len;
	int				endian;
	int				is_visible;
	int				pos_x;
	int				pos_y;
}	t_fyou;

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
	int				hit_door;
	int				side;
	double			perp_wall_dist;
	int				line_height;
	int				draw_start;
	int				draw_end;
	int				intensity;
	int				color;
	double			wall_x;		// Posición exacta donde golpea el rayo
	int				tex_x;		// Coordenada X en la textura
	double			step;		// Cuánto avanzar en textura por píxel
	double			tex_pos;	// Posición actual en textura (Y)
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
	/* velocity for simple momentum / acceleration */
	double			vel_x;
	double			vel_y;
} t_player;

typedef struct s_keys
{
	int				w;
	int				a;
	int				s;
	int				d;
	int				left;
	int				right;
	int				e;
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

	//	Listas enlazadas de texturas para animaciones
	t_texture_node	*no_textures;
	t_texture_node	*so_textures;
	t_texture_node	*we_textures;
	t_texture_node	*ea_textures;
	t_texture_node	*door_textures;

	//	Punteros a la textura actual de cada dirección
	t_texture_node	*current_no;
	t_texture_node	*current_so;
	t_texture_node	*current_we;
	t_texture_node	*current_ea;
	t_texture_node	*current_door;

	//	Variables de control de animación
	int				anim_frame;
	int				anim_speed;

	int				f_color;
	int				c_color;

	int				tex_width;
	int				tex_height;
	int				tex_bpp;
	int				tex_line_len;
	int				tex_endian;
}					t_config;

typedef struct s_printer
{
	void			*ascii[255];
	void			*addr[255];
	int				width;				// Ancho de la imagen
	int				height;				// Alto de la imagen
	int				ascii_bpp[255];
	int				ascii_line_len[255];
	int				ascii_endian[255];
}					t_printer;

typedef struct s_counter
{
	void			*ascii[11];
	void			*addr[11];
	int				width;				// Ancho de la imagen
	int				height;				// Alto de la imagen
	int				ascii_bpp[11];
	int				ascii_line_len[11];
	int				ascii_endian[11];
}					t_counter;

typedef struct data
{
	void			*mlx;
	void			*window;

	void			*start_screen_img;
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

	t_door			*doors;				// array dinámico de puertas
	int				door_count;			// número total de puertas
	t_fyou			fyou;
	t_wheel			wheel;
	t_printer		printer;			// Estructura para el 3,2,1...
	t_counter		counter;			// Estructura para el velocímetro
}					t_data;

//	GAME START FUNCTIONS

void				draw_start_screen(t_data *data);
void				draw_countdown_screen(t_data *data);

//	GRAPHIC FUNCTIONS

int					draw_loop(t_data *data);
void				dda_doors(t_data *data);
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
int					check_extension(const char *filename, const char *extension);

//	PLAYER MOVEMENT FUNCTIONS

int					get_speed(t_data *data);
void				move_left(t_data *data);
void				move_right(t_data *data);
void				move_forward(t_data *data);
void				move_backward(t_data *data);
void				process_movement(t_data *data);
void				update_player_physics(t_data *data);
void				movement_keys(t_data *data, int keycode);
int					is_walkable(t_data *data, double x, double y);

//	PLAYER ROTATION FUNCTIONS

void				rotate_left(t_data *data);
void				rotate_right(t_data *data);
int					mouse_move(int x, int y, t_data *data);
void				rotate_player(t_data *data, double angle);
int					mouse_move_manager(int x, int y, t_data *data);

//	STEERING WHEEL FUNCTIONS

int					load_wheel_sprites(t_data *data);
void				draw_wheel_sprite(t_data *data);
void				update_wheel_frame(t_data *data);
void				destroy_wheel_sprites(t_data *data);

//	FYOU SPRITE FUNCTIONS

int					load_fyou_sprite(t_data *data);
void				draw_fyou_sprite(t_data *data);
void				toggle_fyou_sprite(t_data *data);
void				destroy_fyou_sprite(t_data *data);

//	PRINTER FUNCTIONS (3,2,1,GO! and speedometer)

int					load_counter_textures(t_data *data);
int					load_printer_textures(t_data *data);
unsigned int		read_pixel_color(char *pixel, int bpp_bytes);
void				ft_counter(t_data *data, int x, int y, int n);
int					loading_printer(t_data *data, int i, int *w, int *h);
void				ft_countdown(t_data *data, int x, int y, const char *str);

//	TEXTURE MANAGEMENT FUNCTIONS

int					load_textures(t_data *data);
void				destroy_textures(t_data *data);
void				update_animation(t_data *data);
int					format_color_value(char *line);
void				print_texture_info(t_data *data);
int					get_textures(t_config *config, char *line);

//	TEXTURE LIST FUNCTIONS (for animated textures)

t_texture_node		*create_texture_node(char *path);
void				free_texture_list(void *mlx, t_texture_node *list);
int					load_texture_list(t_data *data, t_texture_node *list);
int					add_texture_to_list(t_texture_node **list, char *path);

// DOOR INTERACTION

int					init_doors(t_data *data);
void				interact_with_door(t_data *data);

//	GENERAL MANAGEMENT FUNCTIONS

void				free_mtrx(char **mtrx);
void				init_data(t_data *data);
int					close_protocol(t_data *data);

#endif
