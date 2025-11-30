/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement_2.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 18:50:33 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 18:51:36 by labia-fe         ###   ########.fr       */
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
