/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:05:46 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/11 15:46:25 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Frees an array of allocated pointers
void	free_mtrx(char **mtrx)
{
	size_t	i;

	i = 0;
	while (mtrx[i])
	{
		free(mtrx[i]);
		mtrx[i] = NULL;
		i++;
	}
	free(mtrx);
}

//	Initializes the main data structure to a safe default state
void	init_data(t_data *data)
{
	if (!data)
		return ;
	ft_bzero(data, sizeof(*data));
	data->mlx = NULL;
	data->window = NULL;
	data->img = NULL;
	data->addr = NULL;
	data->fps_count = NULL;
	data->config.file = NULL;
	data->config.no_texture = NULL;
	data->config.so_texture = NULL;
	data->config.ea_texture = NULL;
	data->config.we_texture = NULL;
	data->config.no_img = NULL;
	data->config.so_img = NULL;
	data->config.ea_img = NULL;
	data->config.we_img = NULL;
	data->keys.w = 0;
	data->keys.a = 0;
	data->keys.s = 0;
	data->keys.d = 0;
	data->keys.left = 0;
	data->keys.right = 0;
	data->game_state = STATE_START_SCREEN;
	data->countdown = 3;
	data->countdown_timer = 1.0;
}

//	Handles the window close event and frees resources
int	close_protocol(t_data *data)
{
	if (!data)
		return (0);
	if (data->mlx)
		mlx_loop_end(data->mlx);
	destroy_kart_sprites(data);
	destroy_textures(data);
	if (data->img)
		mlx_destroy_image(data->mlx, data->img);
	data->img = NULL;
	if (data->window)
		mlx_destroy_window(data->mlx, data->window);
	data->window = NULL;
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		free(data->mlx);
	}
	data->mlx = NULL;
	if (data->fps_count)
		free(data->fps_count);
	data->fps_count = NULL;
	if (data->config.file)
		free_mtrx(data->config.file);
	data->config.file = NULL;
	return (exit(0), 0);
}
