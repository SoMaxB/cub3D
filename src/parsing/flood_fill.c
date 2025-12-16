/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 20:18:28 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/16 15:26:38 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Recursive flood fill algorithm
//	RETURN VALUES: 0 if OK, 1 if KO
static int	flood_fill_recursive(t_data *data, int y, int x)
{
	size_t	row_len;

	if (y < 0 || y >= data->map.height)
		return (1);
	if (!data->map.grid[y])
		return (1);
	row_len = ft_strlen(data->map.grid[y]);
	if (x < 0 || (size_t)x >= row_len)
		return (1);
	if (data->map.grid[y][x] == ' ' || data->map.grid[y][x] == '\0')
		return (1);
	if (data->map.grid[y][x] == '1' || data->map.grid[y][x] == 'X'
		|| data->map.grid[y][x] == 'd')
		return (0);
	if (data->map.grid[y][x] == '0')
		data->map.grid[y][x] = 'X';
	if (data->map.grid[y][x] == 'D')
		data->map.grid[y][x] = 'd';
	if (flood_fill_recursive(data, y + 1, x) || flood_fill_recursive(data, y
			- 1, x) || flood_fill_recursive(data, y, x + 1)
		|| flood_fill_recursive(data, y, x - 1))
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
			if (data->map.grid[i][j] == 'd')
				data->map.grid[i][j] = 'D';
			j++;
		}
		i++;
	}
}

//	Performs flood fill to check if the playable area is closed
//	RETURN VALUES: 0 if OK, 1 if KO
int	flood_fill(t_data *data, int y, int x)
{
	int	result;

	result = flood_fill_recursive(data, y, x);
	restore_map(data);
	return (result);
}
