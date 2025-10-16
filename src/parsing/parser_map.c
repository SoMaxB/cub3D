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

// int	draw_minimap()
// {
	
// }

//	Extracts the map and stores it in data structure
//	RETURN VALUES: 0 if OK, 1 if KO
int	get_map(t_config *config, char **file)
{
	if (!config || !file)
		return (1);
	config->map.grid = file;
	return (0);
}
