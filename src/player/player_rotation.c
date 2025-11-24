/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 07:14:55 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/23 18:04:50 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Rotates player and camera by a given angle
//	Positive angle = clockwise, Negative angle = counter-clockwise
//	RETURN VALUES: void
void	rotate_player(t_data *data, double angle)
{
	double	old_dir_x;
	double	old_plane_x;
	double	old_vel_x;

	old_dir_x = data->player.dir_x;
	data->player.dir_x = data->player.dir_x * cos(angle)
		- data->player.dir_y * sin(angle);
	data->player.dir_y = old_dir_x * sin(angle) + data->player.dir_y
		* cos(angle);
	/* Rotate velocity vector so momentum follows facing direction */
	old_vel_x = data->player.vel_x;
	data->player.vel_x = data->player.vel_x * cos(angle)
		- data->player.vel_y * sin(angle);
	data->player.vel_y = old_vel_x * sin(angle) + data->player.vel_y * cos(angle);
	old_plane_x = data->player.camera.plane_x;
	data->player.camera.plane_x = data->player.camera.plane_x * cos(angle)
		- data->player.camera.plane_y * sin(angle);
	data->player.camera.plane_y = old_plane_x * sin(angle)
		+ data->player.camera.plane_y * cos(angle);
}

//	Rotates player and camera to the right (clockwise)
//	RETURN VALUES: void
void	rotate_right(t_data *data)
{
	rotate_player(data, ROT_SPEED);
}

//	Rotates player and camera to the left (counter-clockwise)
//	RETURN VALUES: void
void	rotate_left(t_data *data)
{
	rotate_player(data, -ROT_SPEED);
}

//	Checks if a position is a valid walkable space
//	RETURN VALUES: 1 if walkable, 0 if wall or invalid
int	is_walkable(t_data *data, double x, double y)
{
	int		map_x;
	int		map_y;
	int		i;
	char	tile;

	map_x = (int)x;
	map_y = (int)y;
	if (map_x < 0 || map_x >= data->map.width || map_y < 0
		|| map_y >= data->map.height)
		return (0);
	if (map_y >= data->map.height || !data->map.grid[map_y])
		return (0);
	if (map_x >= (int)ft_strlen(data->map.grid[map_y]))
		return (0);
	tile = data->map.grid[map_y][map_x];
	if (tile == '1')
		return (0);
	// NUEVO: Comprobar puertas cerradas
	if (tile == 'D')
	{
		i = -1;
		while (++i < data->door_count)
		{
			if (data->doors[i].x == map_x && data->doors[i].y == map_y)
			{
				if (data->doors[i].is_open)
					return (1);  // Puerta abierta = walkable
				else
					return (0);  // Puerta cerrada = muro
			}
		}
	}
	return (1);
}
