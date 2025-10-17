/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:44:56 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/16 16:18:05 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Validates map characters (0, 1, N, S, E, W, spaces)
//	RETURN VALUES: 0 if OK, 1 if KO
static int	validate_map_chars(char **map)
{
	int		i;
	int		j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' && 
				map[i][j] != 'N' && map[i][j] != 'S' && 
				map[i][j] != 'E' && map[i][j] != 'W' && 
				map[i][j] != ' ')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

//	Finds player position and validates there's exactly one
//	RETURN VALUES: 0 if OK, 1 if KO
static int	find_player(t_map *map)
{
	int		i;
	int		j;
	int		player_count;

	i = 0;
	player_count = 0;
	map->player.x = -1;
	map->player.y = -1;
	while (map->grid[i])
	{
		j = 0;
		while (map->grid[i][j])
		{
			if (map->grid[i][j] == 'N' || map->grid[i][j] == 'S' ||
				map->grid[i][j] == 'E' || map->grid[i][j] == 'W')
			{
				player_count++;
				map->player.x = j;
				map->player.y = i;
				map->player.orientation = map->grid[i][j];
			}
			j++;
		}
		i++;
	}
	if (player_count != 1)
		return (1);
	return (0);
}

//	Calculates map dimensions
static void	calculate_map_size(t_map *map)
{
	int		i;
	int		current_width;

	map->height = 0;
	map->width = 0;
	i = 0;
	while (map->grid[i])
	{
		current_width = ft_strlen(map->grid[i]);
		if (current_width > map->width)
			map->width = current_width;
		map->height++;
		i++;
	}
}

//	Simple validation: check borders are walls
//	RETURN VALUES: 0 if OK (closed), 1 if KO (open)
static int	validate_map_closed(t_map *map)
{
	int		i;
	int		j;

	i = 0;
	while (i < map->height)
	{
		j = 0;
		while (j < (int)ft_strlen(map->grid[i]))
		{
			if (map->grid[i][j] == '0' || map->grid[i][j] == 'N' || 
				map->grid[i][j] == 'S' || map->grid[i][j] == 'E' || 
				map->grid[i][j] == 'W')
			{
				if (i == 0 || i == map->height - 1)
					return (1);
				if (j == 0 || j == (int)ft_strlen(map->grid[i]) - 1)
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

//	Extracts the map and validates it completely
//	RETURN VALUES: 0 if OK, 1 if KO
int	get_map(t_config *config, char **file)
{
	if (!config || !file)
		return (1);
	config->map.grid = file;
	if (validate_map_chars(config->map.grid) != 0)
		return (1);
	calculate_map_size(&config->map);
	if (find_player(&config->map) != 0)
		return (1);
	if (validate_map_closed(&config->map) != 0)
		return (1);
	return (0);
}
