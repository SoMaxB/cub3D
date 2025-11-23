/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_interaction.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/22 12:58:15 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/22 12:58:48 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Finds the nearest door within interaction range
//	RETURN VALUES: door index if found, -1 if none
static int	find_nearest_door(t_data *data)
{
	int		i;
	double	dx;
	double	dy;
	double	dist;

	i = 0;
	while (i < data->door_count)
	{
		dx = data->doors[i].x + 0.5 - data->player.pos_x;
		dy = data->doors[i].y + 0.5 - data->player.pos_y;
		dist = sqrt(dx * dx + dy * dy);
		if (dist < 1.5)
			return (i);
		i++;
	}
	return (-1);
}

//	Toggles door state (open/closed)
//	RETURN VALUES: void
void	toggle_door(t_data *data, int door_idx)
{
	if (door_idx < 0 || door_idx >= data->door_count)
		return ;
	data->doors[door_idx].is_open = !data->doors[door_idx].is_open;
	if (data->doors[door_idx].is_open)
		data->doors[door_idx].open_progress = 1.0f;
	else
		data->doors[door_idx].open_progress = 0.0f;
}

//	Handles door interaction when player presses E
//	RETURN VALUES: void
void	interact_with_door(t_data *data)
{
	int	nearest;

	nearest = find_nearest_door(data);
	if (nearest >= 0)
		toggle_door(data, nearest);
}
