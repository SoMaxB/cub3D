/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 05:51:03 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/29 20:00:27 by jorbarro         ###   ########.fr       */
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

//	Select texture for horizontal walls (side == 0)
//	RETURN VALUES: pointer to texture data or NULL
static char	*select_horizontal_texture(t_data *data)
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
	return (NULL);
}

//	Select texture for vertical walls (side == 1)
//	RETURN VALUES: pointer to texture data or NULL
static char	*select_vertical_texture(t_data *data)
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
	return (NULL);
}

//	Selects the correct texture based on ray direction and side
//	Uses current_* pointers from animation system
//	RETURN VALUES: pointer to texture data
char	*select_texture(t_data *data)
{
	if (data->rc.hit_door)
		return (data->config.current_door->addr);
	if (data->rc.side == 0)
		return (select_horizontal_texture(data));
	else
		return (select_vertical_texture(data));
}
