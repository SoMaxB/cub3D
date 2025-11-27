/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 21:06:32 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/27 11:45:43 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Perform DDA to find wall hit
static void	perform_dda(t_data *data)
{
	int		i;
	char	tile;

	data->rc.hit_door = 0;
	while (data->rc.hit == 0)
	{
		if (data->rc.side_dist_x < data->rc.side_dist_y)
		{
			data->rc.side_dist_x += data->rc.delta_dist_x;
			data->rc.map_x += data->rc.step_x;
			data->rc.side = 0;
		}
		else
		{
			data->rc.side_dist_y += data->rc.delta_dist_y;
			data->rc.map_y += data->rc.step_y;
			data->rc.side = 1;
		}
		if (data->rc.map_y < 0 || data->rc.map_y >= data->map.height
			|| data->rc.map_x < 0 || data->rc.map_x >= data->map.width)
		{
			data->rc.hit = 1;
			break ;
		}
		tile = data->map.grid[data->rc.map_y][data->rc.map_x];
		// Comprobar puertas primero
		if (tile == 'D')
		{
			i = -1;
			while (++i < data->door_count)
			{
				if (data->doors[i].x == data->rc.map_x
					&& data->doors[i].y == data->rc.map_y)
				{
					if (!data->doors[i].is_open) // Puerta cerrada
					{
						data->rc.hit_door = 1;
						data->rc.hit = 1;
					}
					// Si está abierta, no hacer nada (dejar pasar el rayo)
					break ;
				}
			}
		}
		// Solo bloquear si es pared (no puerta)
		else if (tile == '1')
			data->rc.hit = 1;
	}
}

//	Calculate perpendicular wall distance and line height
static void	compute_distance_and_line(t_data *data)
{
	if (data->rc.side == 0)
	{
		if (data->rc.ray_dir_x == 0.0)
			data->rc.perp_wall_dist = 1e-6;
		else
			data->rc.perp_wall_dist = (data->rc.map_x - data->player.pos_x + (1
						- data->rc.step_x) / 2.0) / data->rc.ray_dir_x;
	}
	else
	{
		if (data->rc.ray_dir_y == 0.0)
			data->rc.perp_wall_dist = 1e-6;
		else
			data->rc.perp_wall_dist = (data->rc.map_y - data->player.pos_y + (1
						- data->rc.step_y) / 2.0) / data->rc.ray_dir_y;
	}
	if (data->rc.perp_wall_dist <= 0.0)
		data->rc.perp_wall_dist = 1e-6;
	data->rc.line_height = (int)(V_RES / data->rc.perp_wall_dist);
	data->rc.draw_start = -data->rc.line_height / 2 + V_RES / 2;
	if (data->rc.draw_start < 0)
		data->rc.draw_start = 0;
	data->rc.draw_end = data->rc.line_height / 2 + V_RES / 2;
	if (data->rc.draw_end >= V_RES)
		data->rc.draw_end = V_RES - 1;
}

//	Apply distance-based shading and draw the vertical wall slice
/*static void	shade_and_draw(t_data *data, int x)
{
	double			shade;
	int				y;
	unsigned int	color;
	int				tex_y;
	int				y;

	shade = 1.0 / (1.0 + data->rc.perp_wall_dist * 0.08);
	if (shade < 0.0)
		shade = 0.0;
	if (shade > 1.0)
		shade = 1.0;
	data->rc.intensity = (int)(shade * 255.0);
	if (data->rc.side == 1)
		data->rc.intensity = (int)(data->rc.intensity * 0.7);
	if (data->rc.intensity < 0)
		data->rc.intensity = 0;
	if (data->rc.intensity > 255)
		data->rc.intensity = 255;
	data->rc.color = (data->rc.intensity << 16) | (data->rc.intensity << 8)
		| data->rc.intensity;
	y = data->rc.draw_start;
	while (y <= data->rc.draw_end)
	{
		draw_pixel(data, x, y, data->rc.color);
		y++;
	}
}*/
// Helper: perform per-pixel textured column draw
static void	draw_texture_loop(t_data *data, char *texture, int tex_bpp_bytes,
		char *dst)
{
	unsigned int	color;
	int				tex_y;
	int				y;

	y = data->rc.draw_start;
	while (y <= data->rc.draw_end)
	{
		tex_y = (int)data->rc.tex_pos & (SPRITE_SIZE - 1);
		data->rc.tex_pos += data->rc.step;
		color = *(unsigned int *)(texture + tex_y * data->config.tex_line_len
				+ data->rc.tex_x * tex_bpp_bytes);
		if (data->rc.side == 1)
			color = (color >> 1) & 0x7F7F7F;
		*(unsigned int *)dst = color;
		dst += data->line_length;
		y++;
	}
}

// Draw textured vertical wall slice (prepares values and delegates loop)
static void	draw_textured_wall(t_data *data, int x)
{
	char	*texture;
	char	*dst;
	int		tex_bpp_bytes;

	texture = select_texture(data);
	if (!texture)
		return ;
	tex_bpp_bytes = data->config.tex_bpp / 8;
	calculate_wall_x(data);
	calculate_tex_x(data);
	data->rc.step = (double)SPRITE_SIZE / data->rc.line_height;
	data->rc.tex_pos = (data->rc.draw_start - V_RES / 2 + data->rc.line_height
			/ 2) * data->rc.step;
	dst = data->addr + (data->rc.draw_start * data->line_length + x
			* (data->bits_per_pixel / 8));
	draw_texture_loop(data, texture, tex_bpp_bytes, dst);
}

//	Render a single frame using DDA, walls are white and darken with distance
void	render_frame(t_data *data)
{
	int	x;

	if (!data || !data->map.grid)
		return ;
	x = 0;
	while (x < H_RES)
	{
		init_ray_direction_and_delta(data, x);
		init_step_and_side_dist(data);
		perform_dda(data);
		compute_distance_and_line(data);
		draw_textured_wall(data, x);
		x++;
	}
}
