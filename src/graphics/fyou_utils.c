/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fyou_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 19:41:56 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/29 19:45:47 by jorbarro         ###   ########.fr       */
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
