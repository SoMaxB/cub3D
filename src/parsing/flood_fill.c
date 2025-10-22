/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 20:18:28 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/23 00:19:16 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

static int	flood_fill_recursive(t_data *data, int y, int x)
{
	if (x < 0 || x >= data->map.width || y < 0 || y >= data->map.height || data->map.grid[y][x] == ' ' || !data->map.grid[y][x])
		return (1);
	if (data->map.grid[y][x] == '1' || data->map.grid[y][x] == 'X')
		return (0);
	if (data->map.grid[y][x] == '0')
	{
		data->map.grid[y][x] = 'X';
	}
	if (flood_fill_recursive(data, y + 1, x) ||
			flood_fill_recursive(data, y - 1, x) ||
			flood_fill_recursive(data, y, x + 1) ||
			flood_fill_recursive(data, y, x - 1))
		return (1);
	return (0);
}

//	Restores the map after flood fill
static void	restore_map(t_data *data)
{
	int	i;
	int	j;

	i = 0;
	while (i < data->map.height && data->map.grid[i])
	{
		j = 0;
		while (data->map.grid[i][j])
		{
			if (data->map.grid[i][j] == 'X')
				data->map.grid[i][j] = '0';
			j++;
		}
		i++;
	}
}

//	Performs flood fill to check if the map is closed
//	RETURN VALUES: 0 if OK, 1 if KO
int	flood_fill(t_data *data, int y, int x)
{
	int result;

	result = flood_fill_recursive(data, y, x);
	restore_map(data);
	if (result == 1)
		printf("⚠️ Flood Fill\n");
	else
		printf("✅ Flood Fill\n");
	return (result);
}
