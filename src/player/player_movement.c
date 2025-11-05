/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 06:35:43 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/05 00:10:00 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Checks if a position is a valid walkable space
//	RETURN VALUES: 1 if walkable, 0 if wall or invalid
static int	is_walkable(t_data *data, double x, double y)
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

//	Checks collision in all four corners around the player
//	This prevents the player from getting stuck in walls
//	RETURN VALUES: 1 if can move, 0 if collision
static int	check_collision(t_data *data, double new_x, double new_y)
{
	if (!is_walkable(data, new_x + COLLISION_MARGIN, new_y + COLLISION_MARGIN))
		return (0);
	if (!is_walkable(data, new_x - COLLISION_MARGIN, new_y + COLLISION_MARGIN))
		return (0);
	if (!is_walkable(data, new_x + COLLISION_MARGIN, new_y - COLLISION_MARGIN))
		return (0);
	if (!is_walkable(data, new_x - COLLISION_MARGIN, new_y - COLLISION_MARGIN))
		return (0);
	return (1);
}

//	Moves player forward (W key)
//	RETURN VALUES: void
void	move_forward(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player.pos_x + data->player.dir_x * MOVE_SPEED;
	new_y = data->player.pos_y + data->player.dir_y * MOVE_SPEED;
	if (check_collision(data, new_x, new_y))
	{
		data->player.pos_x = new_x;
		data->player.pos_y = new_y;
	}
}

//	Moves player backward (S key)
//	RETURN VALUES: void
void	move_backward(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player.pos_x - data->player.dir_x * MOVE_SPEED;
	new_y = data->player.pos_y - data->player.dir_y * MOVE_SPEED;
	if (check_collision(data, new_x, new_y))
	{
		data->player.pos_x = new_x;
		data->player.pos_y = new_y;
	}
}

//	Moves player left (A key - strafe)
//	RETURN VALUES: void
void	move_left(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player.pos_x + data->player.dir_y * MOVE_SPEED;
	new_y = data->player.pos_y - data->player.dir_x * MOVE_SPEED;
	if (check_collision(data, new_x, new_y))
	{
		data->player.pos_x = new_x;
		data->player.pos_y = new_y;
	}
}

//	Moves player right (D key - strafe)
//	RETURN VALUES: void
void	move_right(t_data *data)
{
	double	new_x;
	double	new_y;

	new_x = data->player.pos_x - data->player.dir_y * MOVE_SPEED;
	new_y = data->player.pos_y + data->player.dir_x * MOVE_SPEED;
	if (check_collision(data, new_x, new_y))
	{
		data->player.pos_x = new_x;
		data->player.pos_y = new_y;
	}
}
