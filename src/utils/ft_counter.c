/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_counter.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 17:28:50 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 19:55:31 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

#define DASH 10 // Index for no number "-"

//	Reads the xpm file and draws everything but the chroma key pixels
static void	draw_number(t_data *data, int x, int y, int n)
{
	int				off_y;
	int				off_x;
	int				bpp_bytes;
	unsigned int	color;

	bpp_bytes = data->counter.ascii_bpp[n] / 8;
	off_y = 0;
	while (off_y < data->counter.height)
	{
		off_x = 0;
		while (off_x < data->counter.width)
		{
			color = read_pixel_color(data->counter.addr[n] + (off_y
						* data->counter.ascii_line_len[n] + off_x * bpp_bytes),
					bpp_bytes);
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

//	Draws the a 3 digit counter at position (x, y)
void	ft_counter(t_data *data, int x, int y, int n)
{
	int	i;
	int	digit;

	if (!data || data->counter.width <= 0 || data->counter.height <= 0)
		return ;
	i = 0;
	while (n > 9)
	{
		digit = n % 10;
		n = n / 10;
		draw_number(data, x, y, digit);
		i++;
		x -= data->counter.width;
	}
	if (n > 0)
		draw_number(data, x, y, n);
	else
		draw_number(data, x, y, DASH);
	x -= data->counter.width;
	while (++i <= 2)
	{
		draw_number(data, x, y, DASH);
		x -= data->counter.width;
	}
}
