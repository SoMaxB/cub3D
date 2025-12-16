/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_textures_2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 19:58:31 by jorbarro          #+#    #+#             */
/*   Updated: 2025/12/15 23:35:44 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Helper function to update remaining animations
static void	update_animation_aux(t_data *data)
{
	if (data->config.current_ea && data->config.current_ea->next)
		data->config.current_ea = data->config.current_ea->next;
	else if (data->config.current_ea)
		data->config.current_ea = data->config.ea_textures;
	if (data->config.current_we && data->config.current_we->next)
		data->config.current_we = data->config.current_we->next;
	else if (data->config.current_we)
		data->config.current_we = data->config.we_textures;
	if (data->config.current_door && data->config.current_door->next)
		data->config.current_door = data->config.current_door->next;
	else if (data->config.current_door)
		data->config.current_door = data->config.door_textures;
}

//	Updates animation frames by cycling to next texture in each list
void	update_animation(t_data *data)
{
	static int	call_count = 0;

	if (!data)
		return ;
	call_count++;
	if (data->config.current_no && data->config.current_no->next)
	{
		data->config.current_no = data->config.current_no->next;
	}
	else if (data->config.current_no)
	{
		data->config.current_no = data->config.no_textures;
	}
	if (data->config.current_so && data->config.current_so->next)
		data->config.current_so = data->config.current_so->next;
	else if (data->config.current_so)
		data->config.current_so = data->config.so_textures;
	update_animation_aux(data);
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
	if ((data->rc.side == 0 && data->rc.ray_dir_x < 0) || (data->rc.side == 1
			&& data->rc.ray_dir_y > 0))
		data->rc.tex_x = SPRITE_SIZE - data->rc.tex_x - 1;
}
