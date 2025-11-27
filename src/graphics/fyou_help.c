/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fyou_help.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 11:34:18 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/27 11:35:49 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Toggle fyou sprite visibility
void	toggle_fyou_sprite(t_data *data)
{
	data->fyou.is_visible = !data->fyou.is_visible;
}

//	Destroy fyou sprite
void	destroy_fyou_sprite(t_data *data)
{
	if (data->mlx && data->fyou.img)
	{
		mlx_destroy_image(data->mlx, data->fyou.img);
		data->fyou.img = NULL;
	}
}
