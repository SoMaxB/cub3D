/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:05:46 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 19:51:52 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Initializes the main data structure to a safe default state
void	init_data(t_data *data)
{
	if (!data)
		return ;
	ft_bzero(data, sizeof(*data));
	data->config.anim_speed = ANIM_SPEED;
	data->game_state = STATE_START_SCREEN;
	data->countdown = 3;
	data->countdown_timer = 1.0;
}

//	Auxiliary function to help close_protocol
//	(Just frees some memory)
void	close_protocol_aux(t_data *data)
{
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
}

//	Handles the window close event and frees resources
//	RETURN VALUES: 0 (returns an int just for mlx_hook compatibility)
int	close_protocol(t_data *data)
{
	if (!data)
		return (0);
	if (data->mlx)
		mlx_loop_end(data->mlx);
	if (data->start_screen_img)
		mlx_destroy_image(data->mlx, data->start_screen_img);
	destroy_fyou_sprite(data);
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
	close_protocol_aux(data);
	return (exit(0), 0);
}

//	Counts textures in a list
//	RETURN VALUES: number of textures
static int	count_textures(t_texture_node *list)
{
	int				count;
	t_texture_node	*current;

	count = 0;
	current = list;
	while (current)
	{
		count++;
		current = current->next;
	}
	return (count);
}

//	Prints information about loaded textures
//	RETURN VALUES: void
void	print_texture_info(t_data *data)
{
	printf("✅ Textures loaded successfully (%dx%d).\n", SPRITE_SIZE,
		SPRITE_SIZE);
	printf("   NO: %d frame(s)\n", count_textures(data->config.no_textures));
	printf("   SO: %d frame(s)\n", count_textures(data->config.so_textures));
	printf("   EA: %d frame(s)\n", count_textures(data->config.ea_textures));
	printf("   WE: %d frame(s)\n", count_textures(data->config.we_textures));
	printf("   DO: %d frame(s)\n", count_textures(data->config.door_textures));
	if (count_textures(data->config.no_textures) > 1
		|| count_textures(data->config.so_textures) > 1
		|| count_textures(data->config.ea_textures) > 1
		|| count_textures(data->config.we_textures) > 1
		|| count_textures(data->config.door_textures) > 1)
		printf("   Animation speed: %d frames\n", data->config.anim_speed);
}
