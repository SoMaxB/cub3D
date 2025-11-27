/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:44:56 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/27 11:39:07 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Validates map characters (0, 1, N, S, E, W, spaces)
//	RETURN VALUES: 0 if OK, 1 if KO
static int	validate_map_chars(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		printf("DEBUG: Validating line %d: [%s]\n", i, map[i]);
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' && map[i][j] != 'N'
				&& map[i][j] != 'S' && map[i][j] != 'E' && map[i][j] != 'W'
				&& map[i][j] != 'D' && map[i][j] != ' ')
			{
				printf("DEBUG: Invalid char '%c' (ASCII %d) at pos [%d][%d]\n",
					map[i][j], map[i][j], i, j);
				return (ft_putstr_fd("Error\n", 2), 1);
			}
			j++;
		}
		i++;
	}
	return (0);
}

//	Auxiliary function for find_player()
static void	find_player_aux(t_data *data, int i, int j, int *player_count)
{
	if (data->map.grid[i][j] == 'N' || data->map.grid[i][j] == 'S'
		|| data->map.grid[i][j] == 'E' || data->map.grid[i][j] == 'W')
	{
		*player_count += 1;
		data->player.x = j;
		data->player.y = i;
		data->player.orientation = data->map.grid[i][j];
		data->map.grid[i][j] = '0';
	}
}

//	Finds player position and ensures there's exactly one
//	RETURN VALUES: 0 if OK, 1 if KO
static int	find_player(t_data *data)
{
	int	i;
	int	j;
	int	player_count;

	i = 0;
	player_count = 0;
	data->player.x = -1;
	data->player.y = -1;
	while (data->map.grid[i])
	{
		j = 0;
		while (data->map.grid[i][j])
		{
			find_player_aux(data, i, j, &player_count);
			j++;
		}
		i++;
	}
	if (player_count != 1)
		return (1);
	return (0);
}

//	Calculates map dimensions
static void	calculate_map_size(t_data *data)
{
	int	i;
	int	current_width;

	data->map.height = 0;
	data->map.width = 0;
	i = 0;
	while (data->map.grid[i])
	{
		current_width = ft_strlen(data->map.grid[i]);
		if (current_width > data->map.width)
			data->map.width = current_width;
		data->map.height++;
		i++;
	}
}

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

//	Initializes door array and stores positions
//	RETURN VALUES: 0 if OK, 1 if KO
static int	init_doors(t_data *data)
{
	int	i;
	int	j;
	int	door_idx;

	data->door_count = count_doors(data->map.grid);
	if (data->door_count == 0)
		return (0);
	data->doors = malloc(sizeof(t_door) * data->door_count);
	if (!data->doors)
		return (ft_putstr_fd("Error\nDoor malloc failed\n", 2), 1);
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
	return (0);
}

//	Extracts the map and validates it completely
//	RETURN VALUES: 0 if OK, 1 if KO
int	get_map(t_data *data, char **file)
{
	if (!data || !file)
		return (1);
	data->map.grid = file;
	if (validate_map_chars(data->map.grid) != 0)
		return (ft_putstr_fd("⚠️ Map characters\n", 2), 1);
	calculate_map_size(data);
	if (find_player(data) != 0)
		return (ft_putstr_fd("⚠️ Player\n", 2), 1);
	if (check_walls(data) != 0)
		return (ft_putstr_fd("⚠️ Map walls\n", 2), 1);
	if (flood_fill(data, data->player.y, data->player.x) != 0)
		return (ft_putstr_fd("⚠️ Flood Fill\n", 2), 1);
	if (init_doors(data) != 0) // ← NUEVO: inicializar puertas
		return (1);
	if (data->door_count > 0 && !data->config.door_textures)
	{
		ft_putstr_fd("Error\nMap has doors but no DO texture defined\n", 2);
		return (1);
	}
	if (data->door_count > 0) // ← NUEVO: mensaje informativo
	{
		ft_putstr_fd("✅ Doors detected: ", 1);
		ft_putnbr_fd(data->door_count, 1);
		ft_putstr_fd("\n", 1);
	}
	ft_putstr_fd("✅ Map is good 👍\n", 1);
	return (0);
}
