/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_doors.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 19:59:37 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 20:03:30 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Counts doors in the map
//	RETURN VALUES: number of doors found
static int	count_doors(char **map)
{
	int	i;
	int	j;
	int	count;

	count = 0;
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == 'D')
				count++;
			j++;
		}
		i++;
	}
	return (count);
}

//	Auxiliary function to initialize doors
static void	init_doors_aux(t_data *data)
{
	int	i;
	int	j;
	int	door_idx;

	door_idx = 0;
	i = -1;
	while (data->map.grid[++i])
	{
		j = -1;
		while (data->map.grid[i][++j])
		{
			if (data->map.grid[i][j] == 'D')
			{
				data->doors[door_idx].x = j;
				data->doors[door_idx].y = i;
				data->doors[door_idx].is_open = 0;
				data->doors[door_idx].open_progress = 0.0f;
				door_idx++;
			}
		}
	}
}

//	Initializes door array and stores positions
//	RETURN VALUES: 0 if OK, 1 if KO
int	init_doors(t_data *data)
{
	data->door_count = count_doors(data->map.grid);
	if (data->door_count == 0)
		return (0);
	data->doors = malloc(sizeof(t_door) * data->door_count);
	if (!data->doors)
		return (ft_putstr_fd("Error\nDoor malloc failed\n", 2), 1);
	init_doors_aux(data);
	return (0);
}
