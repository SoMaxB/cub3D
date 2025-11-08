/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 07:14:55 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/08 19:56:55 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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

//	The function bellow doesnt really belong here but because of
//	Norminette restrictions it cant be in player_movement.c :/

//	Checks if a position is a valid walkable space
//	RETURN VALUES: 1 if walkable, 0 if wall or invalid
int	is_walkable(t_data *data, double x, double y)
{
	int	map_x;
	int	map_y;

	map_x = (int)x;
	map_y = (int)y;
	if (map_x < 0 || map_x >= data->map.width || map_y < 0
		|| map_y >= data->map.height)
		return (0);
	if (map_y >= data->map.height || !data->map.grid[map_y])
		return (0);
	if (map_x >= (int)ft_strlen(data->map.grid[map_y]))
		return (0);
	if (data->map.grid[map_y][map_x] == '1')
		return (0);
	return (1);
}
