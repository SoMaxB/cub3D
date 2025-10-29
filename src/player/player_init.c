/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_init.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 07:14:08 by jorbarro          #+#    #+#             */
/*   Updated: 2025/10/29 07:14:17 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Initializes player direction vectors based on orientation
//	The direction vector determines where the player is looking
//	RETURN VALUES: void
static void	init_direction(t_player *player)
{
	if (player->orientation == 'N')
	{
		player->dir_x = 0;
		player->dir_y = -1;
	}
	else if (player->orientation == 'S')
	{
		player->dir_x = 0;
		player->dir_y = 1;
	}
	else if (player->orientation == 'E')
	{
		player->dir_x = 1;
		player->dir_y = 0;
	}
	else if (player->orientation == 'W')
	{
		player->dir_x = -1;
		player->dir_y = 0;
	}
}

//	Initializes camera plane perpendicular to direction vector
//	The camera plane defines the field of view (FOV)
//	A plane length of 0.66 gives approximately 66 degrees FOV
//	RETURN VALUES: void
static void	init_camera_plane(t_player *player)
{
	if (player->orientation == 'N')
	{
		player->camera.plane_x = 0.66;
		player->camera.plane_y = 0;
	}
	else if (player->orientation == 'S')
	{
		player->camera.plane_x = -0.66;
		player->camera.plane_y = 0;
	}
	else if (player->orientation == 'E')
	{
		player->camera.plane_x = 0;
		player->camera.plane_y = 0.66;
	}
	else if (player->orientation == 'W')
	{
		player->camera.plane_x = 0;
		player->camera.plane_y = -0.66;
	}
}

//	Initializes player position, direction and camera
//	Must be called after player position is found in the map
//	RETURN VALUES: void
void	init_player(t_player *player)
{
	init_direction(player);
	init_camera_plane(player);
}
