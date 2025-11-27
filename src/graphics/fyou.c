/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fyou.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 05:39:28 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/27 11:36:08 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Load fyou sprite
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_fyou_sprite(t_data *data)
{
	int	w;
	int	h;

	data->fyou.img = mlx_xpm_file_to_image(data->mlx,
			"./textures/fyou.xpm", &w, &h);
	if (!data->fyou.img)
	{
		ft_putstr_fd("Error\nFailed to load fyou sprite\n", 2);
		return (1);
	}
	data->fyou.addr = mlx_get_data_addr(data->fyou.img,
			&data->fyou.bpp,
			&data->fyou.line_len,
			&data->fyou.endian);
	data->fyou.width = w;
	data->fyou.height = h;
	data->fyou.is_visible = 0;
	data->fyou.pos_x = (H_RES - w) - 300;
	data->fyou.pos_y = (V_RES - h);
	printf("✅ F You sprite loaded (%dx%d)\n", w, h);
	return (0);
}

//	Get pixel color from fyou sprite (with bounds checking)
static int	get_fyou_pixel(t_data *data, int x, int y)
{
	char	*pixel;
	int		color;

	if (x < 0 || x >= data->fyou.width || y < 0 || y >= data->fyou.height)
		return (CHROMA_KEY);
	if (!data->fyou.addr)
		return (CHROMA_KEY);
	pixel = data->fyou.addr + (y * data->fyou.line_len
			+ x * (data->fyou.bpp / 8));
	color = *(unsigned int *)pixel;
	return (color);
}

//	Check if pixel should be drawn (not chroma key and within bounds)
//	RETURN VALUES: 1 if should draw, 0 otherwise
static int	should_draw_pixel(int color, int screen_x, int screen_y)
{
	if (color == CHROMA_KEY || (color & 0x00FFFFFF) == CHROMA_KEY)
		return (0);
	if (screen_x < 0 || screen_x >= H_RES)
		return (0);
	if (screen_y < 0 || screen_y >= V_RES)
		return (0);
	return (1);
}

//	Draw a single row of the fyou sprite
static void	draw_fyou_row(t_data *data, int y)
{
	int	x;
	int	screen_x;
	int	screen_y;
	int	color;

	x = 0;
	while (x < data->fyou.width)
	{
		color = get_fyou_pixel(data, x, y);
		screen_x = data->fyou.pos_x + x;
		screen_y = data->fyou.pos_y + y;
		if (should_draw_pixel(color, screen_x, screen_y))
			draw_pixel(data, screen_x, screen_y, color);
		x++;
	}
}

//	Draw the fyou sprite with chroma key transparency
void	draw_fyou_sprite(t_data *data)
{
	int	y;

	if (!data->fyou.is_visible || !data->fyou.img)
		return ;
	y = 0;
	while (y < data->fyou.height)
	{
		draw_fyou_row(data, y);
		y++;
	}
}
