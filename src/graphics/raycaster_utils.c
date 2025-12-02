/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycaster_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 18:30:49 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/02 20:39:07 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Auxiliary function for the DDA algorithm
void	dda_doors(t_data *data)
{
	int		i;
	char	tile;

	tile = data->map.grid[data->rc.map_y][data->rc.map_x];
	if (tile == 'D')
	{
		i = -1;
		while (++i < data->door_count)
		{
			if (data->doors[i].x == data->rc.map_x
				&& data->doors[i].y == data->rc.map_y)
			{
				if (!data->doors[i].is_open)
				{
					data->rc.hit_door = 1;
					data->rc.hit = 1;
				}
				break ;
			}
		}
	}
	else if (tile == '1')
		data->rc.hit = 1;
}

//	Calculate ray direction and delta distances
void	init_ray_direction_and_delta(t_data *data, int x)
{
	data->rc.camera_x = 2.0 * x / (double)H_RES - 1.0;
	data->rc.ray_dir_x = data->player.dir_x + data->player.camera.plane_x
		* data->rc.camera_x;
	data->rc.ray_dir_y = data->player.dir_y + data->player.camera.plane_y
		* data->rc.camera_x;
	data->rc.map_x = (int)(data->player.pos_x);
	data->rc.map_y = (int)(data->player.pos_y);
	data->rc.hit = 0;
	data->rc.side = 0;
	if (data->rc.ray_dir_x == 0.0)
		data->rc.delta_dist_x = 1e30;
	else
		data->rc.delta_dist_x = fabs(1.0 / data->rc.ray_dir_x);
	if (data->rc.ray_dir_y == 0.0)
		data->rc.delta_dist_y = 1e30;
	else
		data->rc.delta_dist_y = fabs(1.0 / data->rc.ray_dir_y);
}

//	Initialize step and initial side distances
void	init_step_and_side_dist(t_data *data)
{
	if (data->rc.ray_dir_x < 0.0)
	{
		data->rc.step_x = -1;
		data->rc.side_dist_x = (data->player.pos_x - data->rc.map_x)
			* data->rc.delta_dist_x;
	}
	else
	{
		data->rc.step_x = 1;
		data->rc.side_dist_x = (data->rc.map_x + 1.0 - data->player.pos_x)
			* data->rc.delta_dist_x;
	}
	if (data->rc.ray_dir_y < 0.0)
	{
		data->rc.step_y = -1;
		data->rc.side_dist_y = (data->player.pos_y - data->rc.map_y)
			* data->rc.delta_dist_y;
	}
	else
	{
		data->rc.step_y = 1;
		data->rc.side_dist_y = (data->rc.map_y + 1.0 - data->player.pos_y)
			* data->rc.delta_dist_y;
	}
}

//	Initializes player direction and precise position based on orientation
//	RETURN VALUES: 0 if OK, 1 if KO
int	init_player(t_data *data)
{
	data->player.pos_x = data->player.x + 0.5;
	data->player.pos_y = data->player.y + 0.5;
	if (data->player.orientation == 'N')
	{
		data->player.dir_x = 0.0;
		data->player.dir_y = -1.0;
	}
	else if (data->player.orientation == 'S')
	{
		data->player.dir_x = 0.0;
		data->player.dir_y = 1.0;
	}
	else if (data->player.orientation == 'W')
	{
		data->player.dir_x = -1.0;
		data->player.dir_y = 0.0;
	}
	else if (data->player.orientation == 'E')
	{
		data->player.dir_x = 1.0;
		data->player.dir_y = 0.0;
	}
	else
		return (1);
	return (0);
}

//	Initialize raycaster parameters
//	RETURN VALUES: 0 if OK, 1 if KO
int	init_raycaster(t_data *data)
{
	if (!data)
		return (1);
	if (init_player(data) != 0)
		return (1);
	data->player.camera.plane_x = -data->player.dir_y * FOV;
	data->player.camera.plane_y = data->player.dir_x * FOV;
	return (0);
}
