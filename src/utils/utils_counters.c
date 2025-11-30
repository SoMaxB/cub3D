/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_counters.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 17:02:47 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 19:38:49 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	get_speed(t_data *data)
{
	double	speed;

	speed = sqrt(data->player.vel_x * data->player.vel_x + data->player.vel_y
			* data->player.vel_y);
	return ((int)(speed * 1000));
}

static int	load_counter_2(t_data *data, int i, int *w, int *h)
{
	if (i == 6)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/6.xpm", w, h), 1);
	else if (i == 7)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/7.xpm", w, h), 1);
	else if (i == 8)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/8.xpm", w, h), 1);
	else if (i == 9)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/9.xpm", w, h), 1);
	else if (i == 10)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/-.xpm", w, h), 1);
	return (0);
}

static int	load_counter(t_data *data, int i, int *w, int *h)
{
	if (i == 0)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/0.xpm", w, h), 1);
	else if (i == 1)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/1.xpm", w, h), 1);
	else if (i == 2)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/2.xpm", w, h), 1);
	else if (i == 3)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/3.xpm", w, h), 1);
	else if (i == 4)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/4.xpm", w, h), 1);
	else if (i == 5)
		return (data->counter.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/counters/5.xpm", w, h), 1);
	return (load_counter_2(data, i, w, h));
}

int	load_counter_textures(t_data *data)
{
	int	i;
	int	wh[2];

	i = 0;
	while (load_counter(data, i, &wh[0], &wh[1]))
	{
		if (!data->counter.ascii[i])
			return (1);
		data->counter.addr[i] = mlx_get_data_addr(data->counter.ascii[i],
				&data->counter.ascii_bpp[i], &data->counter.ascii_line_len[i],
				&data->counter.ascii_endian[i]);
		i++;
	}
	data->counter.width = wh[0] - 10;
	data->counter.height = wh[1];
	return (0);
}

//	This function loads the number textures for the printer
//	(The texture for a char is in its ascii value position)
//	(for example char '0' is in 48)
//	RETURN VALUES: 1 if loaded, 0 if not
int	loading_printer(t_data *data, int i, int *w, int *h)
{
	if (i == '1')
		return (data->printer.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/chars/049.xpm", w, h), 1);
	else if (i == '2')
		return (data->printer.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/chars/050.xpm", w, h), 1);
	else if (i == '3')
		return (data->printer.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/chars/051.xpm", w, h), 1);
	else if (i == '!')
		return (data->printer.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/chars/033.xpm", w, h), 1);
	else if (i == 'G')
		return (data->printer.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/chars/071.xpm", w, h), 1);
	else if (i == 'O')
		return (data->printer.ascii[i] = mlx_xpm_file_to_image(data->mlx,
				"textures/chars/079.xpm", w, h), 1);
	return (0);
}
