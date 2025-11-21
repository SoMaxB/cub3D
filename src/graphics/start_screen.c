/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_screen.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 04:23:00 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/11 04:57:58 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Draw a filled rectangle
/*static void	draw_rectangle(t_data *data, int x, int y, int width,
	int height, int color)
{
	int	i;
	int	j;

	j = 0;
	while (j < height)
	{
		i = 0;
		while (i < width)
		{
			if (x + i >= 0 && x + i < H_RES && y + j >= 0 && y + j < V_RES)
				draw_pixel(data, x + i, y + j, color);
			i++;
		}
		j++;
	}
}*/

//	Draw the start screen background
/*static void	draw_start_background(t_data *data)
{
	int	y;
	int	color;

	y = 0;
	while (y < V_RES)
	{
		// Gradiente de negro a azul oscuro
		color = (y * 0x000030) / V_RES;
		draw_rectangle(data, 0, y, H_RES, 1, color);
		y++;
	}
}*/

//	Draw animated "Press SPACE" text
static void	draw_press_space(t_data *data, int center_x, int center_y)
{
	int			blink;
	static int	frame_counter = 0;

	frame_counter++;
	blink = (frame_counter / 90) % 2;
	if (blink)
	{
		mlx_string_put(data->mlx, data->window, center_x - 150,
			center_y + 200, 0xFF0000, ">>> PRESS SPACE TO START <<<");
	}
}

//	Draw decorative racing stripes
/*static void	draw_racing_stripes(t_data *data)
{
	int	i;
	int	y;

	i = 0;
	while (i < 5)
	{
		y = 100 + i * 40;
		draw_rectangle(data, 0, y, H_RES, 10, 0xFF0000);
		draw_rectangle(data, 0, y + 15, H_RES, 10, 0xFFFFFF);
		i++;
	}
}*/

//	Main start screen drawing function
void	draw_start_screen(t_data *data)
{
	int	center_x;
	int	center_y;

	center_x = H_RES / 2;
	center_y = V_RES / 2;
	//draw_start_background(data);
	//draw_racing_stripes(data);
	mlx_string_put(data->mlx, data->window, center_x - 100, center_y - 200,
		0xFFFFFF, "CUB3D RACER");
	mlx_string_put(data->mlx, data->window, center_x - 50, center_y - 150,
		0xFFFF00, "--------");
	mlx_string_put(data->mlx, data->window, center_x - 150, center_y - 50,
		0xCCCCCC, "CONTROLS:");
	mlx_string_put(data->mlx, data->window, center_x - 150, center_y,
		0xAAAAAA, "W A S D  - Move");
	mlx_string_put(data->mlx, data->window, center_x - 150, center_y + 30,
		0xAAAAAA, "MOUSE    - Look around");
	mlx_string_put(data->mlx, data->window, center_x - 150, center_y + 60,
		0xAAAAAA, "ESC      - Exit");
	mlx_string_put(data->mlx, data->window, center_x - 150, center_y + 120,
		0x888888, "Good luck, racer!");
	draw_press_space(data, center_x, center_y);
}

//	Draw countdown screen (3, 2, 1, GO!)
void	draw_countdown_screen(t_data *data)
{
	int		center_x;
	int		center_y;
	char	*text;
	int		color;
	int		size;

	center_x = H_RES / 2;
	center_y = V_RES / 2;
	if (data->countdown > 0)
	{
		text = ft_itoa(data->countdown);
		color = 0xFFFF00;
	}
	else
	{
		text = ft_strdup("GO!");
		color = 0x00FF00;
	}
	size = -1;
	while (size++ < 3)
	{
		mlx_string_put(data->mlx, data->window, center_x - 20 + size,
			center_y + size, color, text);
	}
	free(text);
}
