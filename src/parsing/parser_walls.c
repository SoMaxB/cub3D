/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_walls.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 20:18:28 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/16 15:34:07 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Auxiliary function to actually check upper and lower walls
//	RETURN VALUES: 0 if OK, 1 if KO
static int	checker_vertical(t_data *data, int start, int j)
{
	int	i;
	int	wall_found;

	wall_found = 0;
	i = start;
	while (i < data->map.height && data->map.grid[i][j])
	{
		if (data->map.grid[i][j] == '1')
		{
			wall_found += 1;
			break ;
		}
		i++;
	}
	i = start;
	while (i < data->map.height && data->map.grid[i][j] && wall_found == 1)
	{
		if (data->map.grid[i][j] == '1')
			wall_found += 1;
		i--;
	}
	if (wall_found < 2)
		return (1);
	return (0);
}

//	Auxiliary function to manage upper and lower walls
//	RETURN VALUES: 0 if OK, 1 if KO
static int	check_walls_vertical(t_data *data)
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
		while (j < len)
		{
			if (data->map.grid[i][j] == '0')
				if (checker_vertical(data, i, j) != 0)
					return (1);
			j++;
		}
		i++;
	}
	return (0);
}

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
	int		j;
	char	*row;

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
	if (check_walls_lr(data) != 0 || check_walls_vertical(data) != 0)
		return (1);
	return (0);
}
