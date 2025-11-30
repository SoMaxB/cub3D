/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_textures_2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 19:58:31 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/29 20:01:52 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Calculates wall_x (exact hit point on the wall)
//	RETURN VALUES: void
void	calculate_wall_x(t_data *data)
{
	if (data->rc.side == 0)
		data->rc.wall_x = data->player.pos_y + data->rc.perp_wall_dist
			* data->rc.ray_dir_y;
	else
		data->rc.wall_x = data->player.pos_x + data->rc.perp_wall_dist
			* data->rc.ray_dir_x;
	data->rc.wall_x -= floor(data->rc.wall_x);
}

//	Calculates texture X coordinate
//	RETURN VALUES: void
void	calculate_tex_x(t_data *data)
{
	data->rc.tex_x = (int)(data->rc.wall_x * (double)SPRITE_SIZE);
	if ((data->rc.side == 0 && data->rc.ray_dir_x > 0) || (data->rc.side == 1
			&& data->rc.ray_dir_y < 0))
		data->rc.tex_x = SPRITE_SIZE - data->rc.tex_x - 1;
}
