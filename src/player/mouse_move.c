/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_move.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 01:02:09 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/16 18:41:11 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int mouse_move(int x, int y, t_data *data)
{
	static int	last_x = H_RES / 2;
	int			delta_x;
	double		rot_amount;

	(void)y;
	delta_x = x - last_x;
	rot_amount = delta_x * 0.0002; //ajustar sensibilidad en una macro
	if (rot_amount > 0)
		rotate_player(data, rot_amount);
	else if (rot_amount < 0)
		rotate_player(data, -rot_amount * -1);
	last_x = x;
	if (x < H_RES / 2 || x > H_RES / 2)
	{
		mlx_mouse_move(data->mlx, data->window, H_RES / 2, V_RES / 2);
		last_x = H_RES / 2;
	}
	return 0;
}
