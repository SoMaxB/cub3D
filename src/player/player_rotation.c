/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 07:14:55 by jorbarro          #+#    #+#             */
/*   Updated: 2025/10/29 07:15:01 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

#define ROT_SPEED 0.05

//	Rotates player and camera to the right (clockwise)
//	Uses rotation matrix: [cos -sin] [x]
//	                      [sin  cos] [y]
//	RETURN VALUES: void
void	rotate_right(t_data *data)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = data->player.dir_x;
	data->player.dir_x = data->player.dir_x * cos(ROT_SPEED)
		- data->player.dir_y * sin(ROT_SPEED);
	data->player.dir_y = old_dir_x * sin(ROT_SPEED) + data->player.dir_y
		* cos(ROT_SPEED);
	old_plane_x = data->player.camera.plane_x;
	data->player.camera.plane_x = data->player.camera.plane_x * cos(ROT_SPEED)
		- data->player.camera.plane_y * sin(ROT_SPEED);
	data->player.camera.plane_y = old_plane_x * sin(ROT_SPEED)
		+ data->player.camera.plane_y * cos(ROT_SPEED);
}

//	Rotates player and camera to the left (counter-clockwise)
//	Uses rotation matrix with negative angle
//	RETURN VALUES: void
void	rotate_left(t_data *data)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = data->player.dir_x;
	data->player.dir_x = data->player.dir_x * cos(-ROT_SPEED)
		- data->player.dir_y * sin(-ROT_SPEED);
	data->player.dir_y = old_dir_x * sin(-ROT_SPEED) + data->player.dir_y
		* cos(-ROT_SPEED);
	old_plane_x = data->player.camera.plane_x;
	data->player.camera.plane_x = data->player.camera.plane_x * cos(-ROT_SPEED)
		- data->player.camera.plane_y * sin(-ROT_SPEED);
	data->player.camera.plane_y = old_plane_x * sin(-ROT_SPEED)
		+ data->player.camera.plane_y * cos(-ROT_SPEED);
}
