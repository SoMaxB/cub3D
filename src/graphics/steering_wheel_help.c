/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   steering_wheel_help.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 11:21:42 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/27 11:27:38 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Update wheel frame based on player input (A/D keys)
//	RETURN VALUES: void
void	update_wheel_frame(t_data *data)
{
	if (data->keys.a || data->keys.left)
		data->wheel.current_frame = WHEEL_FRAME_LEFT;
	else if (data->keys.d || data->keys.right)
		data->wheel.current_frame = WHEEL_FRAME_RIGHT;
	else
		data->wheel.current_frame = WHEEL_FRAME_STRAIGHT;
}

//	Destroy all wheel sprite frames
//	RETURN VALUES: void
void	destroy_wheel_sprites(t_data *data)
{
	int	i;

	i = 0;
	while (i < WHEEL_FRAMES)
	{
		if (data->mlx && data->wheel.frames[i])
		{
			mlx_destroy_image(data->mlx, data->wheel.frames[i]);
			data->wheel.frames[i] = NULL;
		}
		i++;
	}
}
