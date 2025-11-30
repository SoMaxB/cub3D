/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 21:43:33 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 19:32:05 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	A really fancy way of freeing all the printer files
static void	free_printer_textures(t_data *data)
{
	int	i;
	int	printer_count;
	int	counter_count;

	if (!data)
		return ;
	printer_count = (int)(sizeof(data->printer.ascii)
			/ sizeof(data->printer.ascii[0]));
	i = 0;
	while (i < printer_count)
	{
		if (data->printer.ascii[i])
			mlx_destroy_image(data->mlx, data->printer.ascii[i]);
		i++;
	}
	counter_count = (int)(sizeof(data->counter.ascii)
			/ sizeof(data->counter.ascii[0]));
	i = 0;
	while (i < counter_count)
	{
		if (data->counter.ascii[i])
			mlx_destroy_image(data->mlx, data->counter.ascii[i]);
		i++;
	}
}

//	Destroys all loaded steering wheel sprites
static void	free_wheel_sprites(t_data *data)
{
	int	i;

	if (!data)
		return ;
	i = 0;
	while (i < WHEEL_FRAMES)
	{
		if (data->wheel.frames[i])
			mlx_destroy_image(data->mlx, data->wheel.frames[i]);
		i++;
	}
}

//	Destroys all loaded texture lists
//	RETURN VALUES: void
void	destroy_textures(t_data *data)
{
	if (!data)
		return ;
	free_wheel_sprites(data);
	free_printer_textures(data);
	if (data->config.no_textures)
		free_texture_list(data->mlx, data->config.no_textures);
	if (data->config.so_textures)
		free_texture_list(data->mlx, data->config.so_textures);
	if (data->config.ea_textures)
		free_texture_list(data->mlx, data->config.ea_textures);
	if (data->config.we_textures)
		free_texture_list(data->mlx, data->config.we_textures);
	if (data->config.door_textures)
		free_texture_list(data->mlx, data->config.door_textures);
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
}

//	Helper function to load all texture lists
//	RETURN VALUES: 0 if OK, 1 if KO
static int	load_textures_aux(t_data *data)
{
	if (load_printer_textures(data) != 0)
		return (destroy_textures(data), 1);
	if (load_counter_textures(data) != 0)
		return (destroy_textures(data), 1);
	if (load_texture_list(data, data->config.no_textures) != 0)
		return (destroy_textures(data), 1);
	if (load_texture_list(data, data->config.so_textures) != 0)
		return (destroy_textures(data), 1);
	if (load_texture_list(data, data->config.ea_textures) != 0)
		return (destroy_textures(data), 1);
	if (load_texture_list(data, data->config.we_textures) != 0)
		return (destroy_textures(data), 1);
	return (0);
}

//	Loads all texture lists from XPM files
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_textures(t_data *data)
{
	if (!data || !data->mlx)
		return (1);
	data->config.tex_width = SPRITE_SIZE;
	data->config.tex_height = SPRITE_SIZE;
	if (load_textures_aux(data) != 0)
		return (1);
	if (data->config.door_textures)
	{
		if (load_texture_list(data, data->config.door_textures) != 0)
			return (destroy_textures(data), 1);
		data->config.current_door = data->config.door_textures;
	}
	else
		data->config.current_door = NULL;
	data->config.current_no = data->config.no_textures;
	data->config.current_so = data->config.so_textures;
	data->config.current_ea = data->config.ea_textures;
	data->config.current_we = data->config.we_textures;
	print_texture_info(data);
	return (0);
}
