/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 05:51:03 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/23 14:54:04 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Gets pixel color from texture at coordinates (x, y)
//	RETURN VALUES: color as integer (0xRRGGBB)
int	get_texture_pixel(char *tex_addr, int tex_line_len, int x, int y)
{
	char	*pixel;
	int		color;

	pixel = tex_addr + (y * tex_line_len + x * 4);
	color = *(unsigned int *)pixel;
	return (color);
}

//	Selects the correct texture based on ray direction and side
//	Now uses current_* pointers from animation system
//	RETURN VALUES: pointer to texture data
char	*select_texture(t_data *data)
{
	if (data->rc.hit_door)
		return (data->config.current_door->addr);
	if (data->rc.side == 0)
	{
		if (data->rc.ray_dir_x > 0)
		{
			if (data->config.current_ea)
				return (data->config.current_ea->addr);
		}
		else
		{
			if (data->config.current_we)
				return (data->config.current_we->addr);
		}
	}
	else
	{
		if (data->rc.ray_dir_y > 0)
		{
			if (data->config.current_so)
				return (data->config.current_so->addr);
		}
		else
		{
			if (data->config.current_no)
				return (data->config.current_no->addr);
		}
	}
	return (NULL);
}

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
	if ((data->rc.side == 0 && data->rc.ray_dir_x > 0)
		|| (data->rc.side == 1 && data->rc.ray_dir_y < 0))
		data->rc.tex_x = SPRITE_SIZE - data->rc.tex_x - 1;
}
