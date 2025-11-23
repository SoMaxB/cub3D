/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:05:46 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/23 03:49:21 by jorbarro         ###   ########.fr       */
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
	data->config.no_textures = NULL;
	data->config.so_textures = NULL;
	data->config.ea_textures = NULL;
	data->config.we_textures = NULL;
	data->config.door_textures = NULL;
	data->config.current_no = NULL;
	data->config.current_so = NULL;
	data->config.current_ea = NULL;
	data->config.current_we = NULL;
	data->config.current_door = NULL;
	data->config.anim_frame = 0;
	data->config.anim_speed = ANIM_SPEED;
	data->keys.w = 0;
	data->keys.a = 0;
	data->keys.s = 0;
	data->keys.d = 0;
	data->keys.left = 0;
	data->keys.right = 0;
	data->keys.e = 0;
	data->doors = NULL;
	data->door_count = 0;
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
	if (data->doors)
		free(data->doors);
	data->doors = NULL;
	data->door_count = 0;
	return (exit(0), 0);
}
