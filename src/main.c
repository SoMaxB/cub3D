/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:48:03 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/16 16:21:42 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"
#include "libft/libft.h"

int	close_protocol(t_data *data)
{
	mlx_loop_end(data->mlx);
	if (data->img)
		mlx_destroy_image(data->mlx, data->img);
	mlx_destroy_window(data->mlx, data->window);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
	free(data->fps_count);
	free_mtrx(data->config.file);
	return (exit(0), 0);
}

int	key_hook(int keycode, t_data *data)
{
	if (keycode == XK_Escape)
		close_protocol(data);
	return (0);
}

//	Ahora con contador de FPS (y no SPF)
int	joe_mama(t_data *data)
{
	static int fps = 0;
	struct timeval	cur;

	draw_image(data);
	fps++;
	gettimeofday(&cur, NULL);
	if (cur.tv_sec > data->start_time.tv_sec)
	{
		free(data->fps_count);
		data->start_time.tv_sec = cur.tv_sec;
		data->fps_count = ft_itoa(fps);
		fps = 0;
	}
	mlx_string_put(data->mlx, data->window, 1870, 50, 0xFFFFFF, data->fps_count);
	return (0);
}

int	init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	data->window = mlx_new_window(data->mlx, H_RES, V_RES, W_NAME);
	if (!data->window)
		return (1);
	data->img = mlx_new_image(data->mlx, H_RES, V_RES);
	data->addr = mlx_get_data_addr(data->img, &data->bits_per_pixel, &data->line_length, &data->endian);
	mlx_hook(data->window, 17, 0, close_protocol, data);
	mlx_loop_hook(data->mlx, joe_mama, data);
	mlx_key_hook(data->window, key_hook, data);
	return (0);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 2)
		return (ft_putstr_fd("Error\nUsage: ./cub3D <maps/map.cub>\n", 2), 2);
	if (validate_input(&data.config, av[1]) != 0)
		return (ft_putstr_fd("Error\nFailed to read config file.\n", 2), 1);
	if (init_mlx(&data) != 0)
		return (printf("mielda 💩\n"), 1);
	gettimeofday(&data.start_time, NULL);
	data.fps_count = ft_itoa(0);
	mlx_loop(data.mlx);
	return (0);
}
