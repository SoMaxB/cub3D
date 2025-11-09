/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 20:18:28 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/09 16:42:43 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Auxiliary function to check left and right walls
//	RETURN VALUES: 0 if OK, 1 if KO
static int	check_walls_lr(t_data *data)
{
	int		i;
	int		j;
	int		len;
	char	*row;
	
	i = 0;
	while (i < data->map.height && data->map.grid[i])
	{
		row = data->map.grid[i];
		len = (int)ft_strlen(row);
		if (len == 0)
			return (1);
		j = 0;
		while (j < len && row[j] == ' ')
			j++;
		if (j < len && row[j] != '1')
			return (1);
		j = len - 1;
		while (j >= 0 && row[j] == ' ')
			j--;
		if (j >= 0 && row[j] != '1')
			return (1);
		i++;
	}
	return (0);
}

//	Checks if the outer walls of the map are closed
//	(first top and bottom, then left and right)
//	RETURN VALUES: 0 if OK, 1 if KO
int	check_walls(t_data *data)
{
	int j;
	char *row;

	if (!data || !data->map.grid || data->map.height <= 0)
		return (1);
	row = data->map.grid[0];
	j = 0;
	while (row && row[j])
	{
		if (row[j] != ' ' && row[j] != '1')
			return (1);
		j++;
	}
	row = data->map.grid[data->map.height - 1];
	j = 0;
	while (row && row[j])
	{
		if (row[j] != ' ' && row[j] != '1')
			return (1);
		j++;
	}
	if (check_walls_lr(data) != 0)
		return (1);
	return (0);
}

//	Recursive flood fill algorithm
//	RETURN VALUES: 0 if OK, 1 if KO
static int	flood_fill_recursive(t_data *data, int y, int x)
{
	size_t row_len;

	if (y < 0 || y >= data->map.height)
		return (1);
	if (!data->map.grid[y])
		return (1);
	row_len = ft_strlen(data->map.grid[y]);
	if (x < 0 || (size_t)x >= row_len)
		return (1);
	if (data->map.grid[y][x] == ' ' || data->map.grid[y][x] == '\0')
		return (1);
	if (data->map.grid[y][x] == '1' || data->map.grid[y][x] == 'X')
		return (0);
	if (data->map.grid[y][x] == '0')
		data->map.grid[y][x] = 'X';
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
