/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:48:03 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/02 00:10:43 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

//	Handles key press events
int	key_hook(int keycode, t_data *data)
{
	if (keycode == XK_Escape)
		close_protocol(data);
	else if (keycode == XK_w || keycode == XK_W)
		move_forward(data);
	else if (keycode == XK_s || keycode == XK_S)
		move_backward(data);
	else if (keycode == XK_a || keycode == XK_A)
		move_left(data);
	else if (keycode == XK_d || keycode == XK_D)
		move_right(data);
	else if (keycode == XK_Left)
		rotate_left(data);
	else if (keycode == XK_Right)
		rotate_right(data);
	return (0);
}

//	Ahora con contador de FPS (y no SPF)
//	RETURN VALUES: 0 always.
int	joe_mama(t_data *data)
{
	static int		fps = 0;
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
	mlx_string_put(data->mlx, data->window, 1870, 47, 0xFFFFFF,
		data->fps_count);
	return (0);
}

//	Initializes the MLX library and related structures
//	RETURN VALUES: 0 if OK, 1 if KO
int	init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (ft_putstr_fd("Error\nMLX initialization failed\n", 2), 1);
	if (load_textures(data) != 0)
		return (close_protocol(data), 1);
	data->window = mlx_new_window(data->mlx, H_RES, V_RES, W_NAME);
	if (!data->window)
		return (ft_putstr_fd("Error\nWindow creation failed\n", 2),
			close_protocol(data), 1);
	data->img = mlx_new_image(data->mlx, H_RES, V_RES);
	if (!data->img)
		return (ft_putstr_fd("Error\nImage creation failed\n", 2),
			close_protocol(data), 1);
	data->addr = mlx_get_data_addr(data->img, &data->bits_per_pixel,
			&data->line_length, &data->endian);
	if (init_raycaster(data) != 0)
		return (ft_putstr_fd("Error\nRaycaster init failed\n", 2),
			close_protocol(data), 1);
	mlx_hook(data->window, 17, 0, close_protocol, data);
	mlx_loop_hook(data->mlx, joe_mama, data);
	mlx_key_hook(data->window, key_hook, data);
	return (0);
}

//	Main function, program entry point
//	RETURN VALUES: 0 if OK, 1 if KO
int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 2)
		return (ft_putstr_fd("Error\nUsage: ./cub3D <maps/map.cub>\n", 2), 2);
	init_data(&data);
	if (validate_input(&data, av[1]) != 0)
		return (ft_putstr_fd("Error\nFailed to read config file.\n", 2),
			close_protocol(&data), 1);
	init_player(&data.player);
	if (init_mlx(&data) != 0)
		return (ft_putstr_fd("Error\nMLX initialization failed.\n", 2),
			close_protocol(&data), 1);
	gettimeofday(&data.start_time, NULL);
	data.fps_count = ft_itoa(0);
	mlx_loop(data.mlx);
	return (0);
}
