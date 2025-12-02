/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_image.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 00:34:01 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/02 21:10:38 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Draws a single pixel at (x, y) with the specified color
void	draw_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

//	Draws a single pixel of the minimap
static void	draw_minimap(t_data *data)
{
	int	i;
	int	j;

	j = (V_RES / 50) + 1;
	while (j > (V_RES / 50) && j < ((V_RES / 50) + V_MINIMAP))
	{
		i = (H_RES / 50) + 1;
		while (i > (H_RES / 50) && i <= ((H_RES / 50) + H_MINIMAP))
		{
			draw_minimap_pixel(data, i, j);
			i++;
		}
		j++;
	}
}

//	Draws the entire game image including HUD
void	draw_image(t_data *data)
{
	int	i;
	int	j;

	j = 0;
	while (j < V_RES)
	{
		i = 0;
		while (i < H_RES)
		{
			if (i > (H_RES / 50) && i < ((H_RES / 50) + H_MINIMAP) && j > (V_RES
					/ 50) && j < ((V_RES / 50) + V_MINIMAP))
				i += H_MINIMAP - 1;
			else if (j > (V_RES / 2))
				draw_pixel(data, i, j, data->config.f_color);
			else
				draw_pixel(data, i, j, data->config.c_color);
			i++;
		}
		j++;
	}
	render_frame(data);
	draw_minimap(data);
	draw_wheel_sprite(data);
	draw_fyou_sprite(data);
	mlx_put_image_to_window(data->mlx, data->window, data->img, 0, 0);
}
