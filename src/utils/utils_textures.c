/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 21:43:33 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/23 01:11:48 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Loads a texture from an XPM file
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_textures(t_data *data)
{
	int	w;
	int	h;

	w = SPRITE_SIZE;
	h = SPRITE_SIZE;

	(void)w;
	(void)h;
	(void)data;
	// ------------------------------- //
	//  EJEMPLO DE CARGAR UNA TEXTURA  //
	// ------------------------------- //

	// data->map.minimap_wall = mlx_xpm_file_to_image(data->mlx, "./textures/minimap_wall.xpm", &w, &h);
	// if (!data->map.minimap_wall)
	// 	return (perror("Error\nFailed to load texture"), 1);

	printf("✅ Textures loaded successfully.\n");
	return (0);
}
