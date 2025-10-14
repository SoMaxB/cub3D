/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:48:03 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/14 22:02:31 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	adios(t_data *data)
{
	mlx_loop_end(data->mlx);
	mlx_destroy_window(data->mlx, data->window);
	mlx_destroy_display(data->mlx);
	free(data->mlx);
	return (exit(0), 0);
}

int	key_hook(int keycode, t_data *data)
{
	if (keycode == XK_Escape)
		adios(data);
	return (0);
}

int	init_mlx(t_data *data)
{
	int	i;
	int	j;

	j = 0;
	data->mlx = mlx_init();
	data->window = mlx_new_window(data->mlx, H_RES, V_RES, W_NAME);
	if (!data->window)
		return (1);
	mlx_hook(data->window, 17, 0, adios, data);
	mlx_key_hook(data->window, key_hook, data);
	while (j < V_RES)
	{
		i = 0;
		while (i < H_RES)
		{
			if (j > (V_RES / 2))
				mlx_pixel_put(data->mlx, data->window, i, j, 3000);
			else
				mlx_pixel_put(data->mlx, data->window, i, j, 70);
			i++;
		}
		j++;
	}
	return (0);
}

int	main(void)
{
	t_data	data;
	
	if (init_mlx(&data) != 0)
		return (printf("mielda 💩\n"), 1);
	mlx_loop(data.mlx);
	return (0);
}
