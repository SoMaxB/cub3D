/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 06:35:43 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/25 02:08:36 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Moves player forward (W key)
//	RETURN VALUES: void
void	move_forward(t_data *data)
{
	data->player.vel_x += data->player.dir_x * MOVE_ACCEL;
	data->player.vel_y += data->player.dir_y * MOVE_ACCEL;
	return ;
}

//	Moves player backward (S key)
//	RETURN VALUES: void
void	move_backward(t_data *data)
{
	data->player.vel_x += -data->player.dir_x * MOVE_ACCEL;
	data->player.vel_y += -data->player.dir_y * MOVE_ACCEL;
	return ;
}

//	Moves player left (A key - strafe)
//	RETURN VALUES: void
void	move_left(t_data *data)
{
	data->player.vel_x += data->player.dir_y * MOVE_ACCEL;
	data->player.vel_y += -data->player.dir_x * MOVE_ACCEL;
	return ;
}

//	Moves player right (D key - strafe)
//	RETURN VALUES: void
void	move_right(t_data *data)
{
	data->player.vel_x += -data->player.dir_y * MOVE_ACCEL;
	data->player.vel_y += data->player.dir_x * MOVE_ACCEL;
	return ;
}

//	Clamp velocity to MAX_SPEED
void	clamp_speed(t_data *data)
{
	double	speed;

	speed = sqrt(data->player.vel_x * data->player.vel_x + data->player.vel_y
			* data->player.vel_y);
	if (speed > MAX_SPEED && speed > 0.0)
	{
		data->player.vel_x = (data->player.vel_x / speed) * MAX_SPEED;
		data->player.vel_y = (data->player.vel_y / speed) * MAX_SPEED;
	}
}
