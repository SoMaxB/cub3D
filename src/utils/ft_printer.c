/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 23:36:09 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 19:38:34 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Loads the textures files for the printer
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_printer_textures(t_data *data)
{
	int	i;
	int	wh[2];

	i = 30;
	while (i < 255)
	{
		if (loading_printer(data, i, &wh[0], &wh[1]))
		{
			if (!data->printer.ascii[i])
				return (1);
			data->printer.addr[i] = mlx_get_data_addr(data->printer.ascii[i],
					&data->printer.ascii_bpp[i],
					&data->printer.ascii_line_len[i],
					&data->printer.ascii_endian[i]);
		}
		i++;
	}
	data->printer.width = wh[0];
	data->printer.height = wh[1];
	return (0);
}

//	Calculates the character index (its ascii value)
//	RETURN VALUES: the character index
static int	get_char_index(const char *s, int pos)
{
	unsigned char	uc;
	int				idx;

	uc = (unsigned char)s[pos];
	idx = (int)uc;
	return (idx);
}

//	Reads the color of a pixel from its address
//	RETURN VALUES: the color as unsigned int
unsigned int	read_pixel_color(char *pixel, int bpp_bytes)
{
	unsigned int	color;
	unsigned char	*p;

	color = 0u;
	if (bpp_bytes == 4)
		color = *(unsigned int *)pixel;
	else if (bpp_bytes == 3)
	{
		p = (unsigned char *)pixel;
		color = (unsigned int)(p[0] | (p[1] << 8) | (p[2] << 16));
	}
	return (color);
}

//	Draws a character texture at position (x,y)
static void	draw_char_texture(t_data *data, int x, int y, int idx)
{
	int				off_y;
	int				off_x;
	int				bpp_bytes;
	unsigned int	color;

	bpp_bytes = data->printer.ascii_bpp[idx] / 8;
	off_y = 0;
	while (off_y < data->printer.height)
	{
		off_x = 0;
		while (off_x < data->printer.width)
		{
			color = read_pixel_color(data->printer.addr[idx] + (off_y
						* data->printer.ascii_line_len[idx] + off_x
						* bpp_bytes), bpp_bytes);
			if (color != CHROMA_KEY && (color & 0x00FFFFFF) != CHROMA_KEY)
			{
				if (x + off_x >= 0 && x + off_x < H_RES && y + off_y >= 0 && y
					+ off_y < V_RES)
					draw_pixel(data, x + off_x, y + off_y, color);
			}
			off_x++;
		}
		off_y++;
	}
}

//	Draws a countdown or text using the printer textures
//	(only works with the following characters
//	'0','1','2','3','G','O','!')
void	ft_countdown(t_data *data, int x, int y, const char *str)
{
	int	i;
	int	idx;

	if (!data || !str || data->printer.width <= 0 || data->printer.height <= 0)
		return ;
	i = 0;
	while (str[i])
	{
		idx = get_char_index(str, i);
		if (idx < 0 || idx > 255 || !data->printer.ascii[idx]
			|| !data->printer.addr[idx])
		{
			i++;
			continue ;
		}
		draw_char_texture(data, x, y, idx);
		x += data->printer.width - 50;
		i++;
	}
}
