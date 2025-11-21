/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   steering_wheel.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 13:43:22 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/18 23:36:25 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Load steering wheel sprite frames
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_wheel_sprites(t_data *data)
{
	char	*paths[WHEEL_FRAMES];
	int		i;
	int		w;
	int		h;

	paths[WHEEL_FRAME_STRAIGHT] = "./textures/wheel_straight.xpm";
	paths[WHEEL_FRAME_LEFT] = "./textures/wheel_left.xpm";
	paths[WHEEL_FRAME_RIGHT] = "./textures/wheel_right.xpm";
	
	i = 0;
	while (i < WHEEL_FRAMES)
	{
		data->wheel.frames[i] = mlx_xpm_file_to_image(data->mlx,
			paths[i], &w, &h);
		if (!data->wheel.frames[i])
		{
			ft_putstr_fd("Error\nFailed to load wheel sprite: ", 2);
			ft_putstr_fd(paths[i], 2);
			ft_putstr_fd("\n", 2);
			return (1);
		}
		data->wheel.frame_addr[i] = mlx_get_data_addr(data->wheel.frames[i],
			&data->config.tex_bpp,
			&data->config.tex_line_len,
			&data->config.tex_endian);
		i++;
	}
	data->wheel.width = w * 3;
	data->wheel.height = h * 3;
	data->wheel.current_frame = WHEEL_FRAME_STRAIGHT;
	data->wheel.rotation_angle = 0.0;
	
	// Posicionar en la parte inferior COMPLETA (como dashboard de coche)
	data->wheel.pos_x = (H_RES - data->wheel.width) / 2;
	data->wheel.pos_y = V_RES - data->wheel.height;  // Pegado abajo
	
	printf("✅ Steering wheel sprites loaded (%dx%d)\n", w, h);
	return (0);
}

//	Get pixel color from wheel sprite
static int	get_wheel_pixel(t_data *data, int frame, int x, int y)
{
	char	*pixel;
	int		color;

	if (y < 0 || y >= data->wheel.height || x < 0 || x >= data->wheel.width)
		return (CHROMA_KEY);
	
	pixel = data->wheel.frame_addr[frame]
		+ (y * data->config.tex_line_len + x * (data->config.tex_bpp / 8));
	color = *(unsigned int *)pixel;
	return (color);
}

//	Draw steering wheel with smooth rotation interpolation
void	draw_wheel_sprite(t_data *data)
{
	int		x;
	int		y;
	int		screen_x;
	int		screen_y;
	int		color;
	int		scale;
	int		frame;

	scale = 3;  // Factor de escala
	frame = data->wheel.current_frame;
	
	y = 0;
	while (y < 64)  // Tamaño original del sprite
	{
		x = 0;
		while (x < 64)
		{
			color = get_wheel_pixel(data, frame, x, y);
			
			if (color != CHROMA_KEY && (color & 0x00FFFFFF) != CHROMA_KEY)
			{
				// Dibujar píxel escalado (como un cuadrado de scale x scale)
				int sy = 0;
				while (sy < scale)
				{
					int sx = 0;
					while (sx < scale)
					{
						screen_x = data->wheel.pos_x + x * scale + sx;
						screen_y = data->wheel.pos_y + y * scale + sy;
						
						if (screen_x >= 0 && screen_x < H_RES
							&& screen_y >= 0 && screen_y < V_RES)
							draw_pixel(data, screen_x, screen_y, color);
						sx++;
					}
					sy++;
				}
			}
			x++;
		}
		y++;
	}
}
//	Update wheel frame SOLO con teclas A/D (NO con mouse)
void	update_wheel_frame(t_data *data)
{
	float	target_angle;
	float	smoothing;

	smoothing = 0.15;  // Velocidad de interpolación (más bajo = más suave)
	target_angle = 0.0;
	
	// Calcular ángulo objetivo según teclas (NO mouse)
	if (data->keys.a)
		target_angle = -1.0;  // Izquierda
	else if (data->keys.d)
		target_angle = 1.0;   // Derecha
	
	// Interpolación suave hacia el ángulo objetivo
	data->wheel.rotation_angle += (target_angle - data->wheel.rotation_angle)
		* smoothing;
	
	// Determinar frame según ángulo actual
	if (data->wheel.rotation_angle < -0.3)
		data->wheel.current_frame = WHEEL_FRAME_LEFT;
	else if (data->wheel.rotation_angle > 0.3)
		data->wheel.current_frame = WHEEL_FRAME_RIGHT;
	else
		data->wheel.current_frame = WHEEL_FRAME_STRAIGHT;
}

//	Destroy all wheel sprite frames
void	destroy_wheel_sprites(t_data *data)
{
	int	i;

	i = 0;
	while (i < WHEEL_FRAMES)
	{
		if (data->mlx && data->wheel.frames[i])
		{
			mlx_destroy_image(data->mlx, data->wheel.frames[i]);
			data->wheel.frames[i] = NULL;
		}
		i++;
	}
}
