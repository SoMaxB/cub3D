/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 06:35:43 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/16 18:39:31 by labia-fe         ###   ########.fr       */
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
	/* Apply forward acceleration to velocity */
	data->player.vel_x += data->player.dir_x * MOVE_ACCEL;
	data->player.vel_y += data->player.dir_y * MOVE_ACCEL;
	return ;
}

//	Moves player backward (S key)
//	RETURN VALUES: void
void	move_backward(t_data *data)
{
	/* Apply backward acceleration to velocity */
	data->player.vel_x += -data->player.dir_x * MOVE_ACCEL;
	data->player.vel_y += -data->player.dir_y * MOVE_ACCEL;
	return ;
}

//	Moves player left (A key - strafe)
//	RETURN VALUES: void
void	move_left(t_data *data)
{
	/* Strafe left (perpendicular to direction) */
	data->player.vel_x += data->player.dir_y * MOVE_ACCEL;
	data->player.vel_y += -data->player.dir_x * MOVE_ACCEL;
	return ;
}

//	Moves player right (D key - strafe)
//	RETURN VALUES: void
void	move_right(t_data *data)
{
	/* Strafe right (perpendicular to direction) */
	data->player.vel_x += -data->player.dir_y * MOVE_ACCEL;
	data->player.vel_y += data->player.dir_x * MOVE_ACCEL;
	return ;
}

//	Clamp velocity to MAX_SPEED
static void	clamp_speed(t_data *data)
{
	double speed;

	speed = sqrt(data->player.vel_x * data->player.vel_x
			+ data->player.vel_y * data->player.vel_y);
	if (speed > MAX_SPEED && speed > 0.0)
	{
		data->player.vel_x = (data->player.vel_x / speed) * MAX_SPEED;
		data->player.vel_y = (data->player.vel_y / speed) * MAX_SPEED;
	}
}

//	Apply friction (when no input) and integrate velocity into position with collision
void	update_player_physics(t_data *data)
{
	double new_x;
	double new_y;

	/* If no movement keys pressed, apply friction */
	if (!data->keys.w && !data->keys.s && !data->keys.a && !data->keys.d)
	{
		data->player.vel_x *= FRICTION;
		data->player.vel_y *= FRICTION;
		if (fabs(data->player.vel_x) < 0.0005)
			data->player.vel_x = 0.0;
		if (fabs(data->player.vel_y) < 0.0005)
			data->player.vel_y = 0.0;
	}

	/* Clamp speed to maximum */
	clamp_speed(data);

	/* Integrate velocity per axis and perform collision checks */
	new_x = data->player.pos_x + data->player.vel_x;
	new_y = data->player.pos_y + data->player.vel_y;
	if (check_collision(data, new_x, data->player.pos_y))
		data->player.pos_x = new_x;
	else
		data->player.vel_x = 0.0;
	if (check_collision(data, data->player.pos_x, new_y))
		data->player.pos_y = new_y;
	else
		data->player.vel_y = 0.0;
}
