/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 06:35:43 by jorbarro          #+#    #+#             */
/*   Updated: 2025/12/04 05:44:27 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	movement_keys(t_data *data, int keycode)
{
	if (keycode == XK_w || keycode == XK_W)
		data->keys.w = 1;
	else if (keycode == XK_s || keycode == XK_S)
		data->keys.s = 1;
	else if (keycode == XK_a || keycode == XK_A)
		data->keys.a = 1;
	else if (keycode == XK_d || keycode == XK_D)
		data->keys.d = 1;
	else if (keycode == XK_Left)
		data->keys.left = 1;
	else if (keycode == XK_Right)
		data->keys.right = 1;
	else if (keycode == XK_e || keycode == XK_E)
		data->keys.e = 1;
}

//	Checks collision in all four corners around the player
//	This prevents the player from getting stuck in walls
//	RETURN VALUES: 1 if can move, 0 if collision
static int	check_collision(t_data *data, double new_x, double new_y)
{
  int temp;

	if (!is_walkable(data, new_x + COLLISION_MARGIN, new_y + COLLISION_MARGIN))
  {
    temp = data->config.f_color;
		data->config.f_color = data->config.c_color;
		data->config.c_color = temp;
    return (0);
  }
	if (!is_walkable(data, new_x - COLLISION_MARGIN, new_y + COLLISION_MARGIN))
		return (0);
	if (!is_walkable(data, new_x + COLLISION_MARGIN, new_y - COLLISION_MARGIN))
		return (0);
	if (!is_walkable(data, new_x - COLLISION_MARGIN, new_y - COLLISION_MARGIN))
		return (0);
	return (1);
}

//	Clamp velocity to MAX_SPEED
static void	clamp_speed(t_data *data)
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

//	Apply friction (when no input) 
//	and integrate velocity into position with collision
void	update_player_physics(t_data *data)
{
	double	new_x;
	double	new_y;

	if (!data->keys.w && !data->keys.s && !data->keys.a && !data->keys.d)
	{
		data->player.vel_x *= FRICTION;
		data->player.vel_y *= FRICTION;
		if (fabs(data->player.vel_x) < 0.0005)
			data->player.vel_x = 0.0;
		if (fabs(data->player.vel_y) < 0.0005)
			data->player.vel_y = 0.0;
	}
	clamp_speed(data);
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
