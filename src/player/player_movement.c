/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 06:35:43 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/08 19:50:37 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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
	double	dx;
	double	dy;

	dx = data->player.dir_x * MOVE_SPEED;
	dy = data->player.dir_y * MOVE_SPEED;
	if (check_collision(data, data->player.pos_x + dx, data->player.pos_y))
		data->player.pos_x += dx;
	if (check_collision(data, data->player.pos_x, data->player.pos_y + dy))
		data->player.pos_y += dy;
}

//	Moves player backward (S key)
//	RETURN VALUES: void
void	move_backward(t_data *data)
{
	double	dx;
	double	dy;

	dx = -data->player.dir_x * MOVE_SPEED;
	dy = -data->player.dir_y * MOVE_SPEED;
	if (check_collision(data, data->player.pos_x + dx, data->player.pos_y))
		data->player.pos_x += dx;
	if (check_collision(data, data->player.pos_x, data->player.pos_y + dy))
		data->player.pos_y += dy;
}

//	Moves player left (A key - strafe)
//	RETURN VALUES: void
void	move_left(t_data *data)
{
	double	dx;
	double	dy;

	dx = data->player.dir_y * MOVE_SPEED;
	dy = -data->player.dir_x * MOVE_SPEED;
	if (check_collision(data, data->player.pos_x + dx, data->player.pos_y))
		data->player.pos_x += dx;
	if (check_collision(data, data->player.pos_x, data->player.pos_y + dy))
		data->player.pos_y += dy;
}

//	Moves player right (D key - strafe)
//	RETURN VALUES: void
void	move_right(t_data *data)
{
	double	dx;
	double	dy;

	dx = -data->player.dir_y * MOVE_SPEED;
	dy = data->player.dir_x * MOVE_SPEED;
	if (check_collision(data, data->player.pos_x + dx, data->player.pos_y))
		data->player.pos_x += dx;
	if (check_collision(data, data->player.pos_x, data->player.pos_y + dy))
		data->player.pos_y += dy;
}
