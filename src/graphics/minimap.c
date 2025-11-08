/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/23 18:10:22 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/08 20:05:41 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Converts screen coordinates to map coordinates for minimap rendering
static void	screen_to_map_coords(t_data *data, t_minimap *minimap)
{
	int	minimap_x;
	int	minimap_y;
	int	center_x;
	int	center_y;

	minimap_x = minimap->screen_x - (H_RES / 50);
	minimap_y = minimap->screen_y - (V_RES / 50);
	center_x = H_MINIMAP / 2;
	center_y = V_MINIMAP / 2;
	minimap->map_x = (int)floor(data->player.pos_x)
		+ (int)floor((double)(minimap_x - center_x) / (double)MINIMAP_PIXEL);
	minimap->map_y = (int)floor(data->player.pos_y)
		+ (int)floor((double)(minimap_y - center_y) / (double)MINIMAP_PIXEL);
}

//	Checks if the given screen coordinates correspond to the player's position
//	for the minimap
//	RETURN VALUES: 1 if yes, 0 if no
static int	is_player_position(t_data *data, int screen_x, int screen_y)
{
	int	player_screen_x;
	int	player_screen_y;

	player_screen_x = (H_RES / 50) + (H_MINIMAP / 2) + (int)((data->player.pos_x
				- (int)data->player.pos_x) * MINIMAP_PIXEL + 0.5);
	player_screen_y = (V_RES / 50) + (V_MINIMAP / 2) + (int)((data->player.pos_y
				- (int)data->player.pos_y) * MINIMAP_PIXEL + 0.5);
	if (screen_x >= player_screen_x - MINIMAP_PIXEL / 2
		&& screen_x < player_screen_x + MINIMAP_PIXEL / 2
		&& screen_y >= player_screen_y - MINIMAP_PIXEL / 2
		&& screen_y < player_screen_y + MINIMAP_PIXEL / 2)
		return (1);
	return (0);
}

//	Gets the color for a minimap tile based on the map data
//	RETURN VALUES: color integer
static int	get_map_tile_color(t_data *data, int map_x, int map_y)
{
	char	tile;

	if (map_x < 0 || map_y < 0 || map_y >= data->map.height)
		return (MINIMAP_DARK_GREY);
	if (map_x >= (int)ft_strlen(data->map.grid[map_y])
		|| data->map.grid[map_y][map_x] == '\0'
		|| data->map.grid[map_y][map_x] == ' ')
		return (MINIMAP_DARK_GREY);
	tile = data->map.grid[map_y][map_x];
	if (tile == '1')
		return (MINIMAP_DARK_GREY);
	else if (tile == '0' || tile == 'N' || tile == 'S' || tile == 'E'
		|| tile == 'W')
		return (MINIMAP_WHITE);
	else
		return (MINIMAP_DARK_GREY);
}

//	Draws a pixel on the minimap at the given screen coordinates
void	draw_minimap_pixel(t_data *data, int screen_x, int screen_y)
{
	t_minimap	minimap;
	int			color;

	minimap.screen_x = screen_x;
	minimap.screen_y = screen_y;
	screen_to_map_coords(data, &minimap);
	if (is_player_position(data, screen_x, screen_y))
		color = MINIMAP_RED;
	else
		color = get_map_tile_color(data, minimap.map_x, minimap.map_y);
	draw_pixel(data, screen_x, screen_y, color);
}
