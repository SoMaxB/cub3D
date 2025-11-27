/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   steering_wheel.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jorbarro <jorbarro@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 00:00:00 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/27 03:01:03 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../../include/cub3d.h"

static int	init_wheel_position(t_data *data, int w, int h);

//	Load steering wheel sprite frames
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_wheel_sprites(t_data *data)
{
	char	*paths[WHEEL_FRAMES];
	int		i;
	int		w;
	int		h;

	paths[WHEEL_FRAME_LEFT] = "./textures/driveleft.xpm";
	paths[WHEEL_FRAME_STRAIGHT] = "./textures/drivefront.xpm";
	paths[WHEEL_FRAME_RIGHT] = "./textures/driveright.xpm";
	i = 0;
	while (i < WHEEL_FRAMES)
	{
		data->wheel.frames[i] = mlx_xpm_file_to_image(data->mlx,
				paths[i], &w, &h);
		if (!data->wheel.frames[i])
			return (ft_putstr_fd("Error\nFailed to load wheel sprite: ", 2),
				ft_putstr_fd(paths[i], 2), ft_putstr_fd("\n", 2), 1);
		data->wheel.frame_addr[i] = mlx_get_data_addr(data->wheel.frames[i],
				&data->wheel.bpp, &data->wheel.line_len,
				&data->wheel.endian);
		i++;
	}
	data->wheel.width = w;
	data->wheel.height = h;
	data->wheel.current_frame = WHEEL_FRAME_STRAIGHT;
	return (init_wheel_position(data, w, h));
}

//	Initialize wheel position (bottom center, half visible)
//	RETURN VALUES: 0 always
static int	init_wheel_position(t_data *data, int w, int h)
{
	data->wheel.pos_x = (H_RES - w) / 2;
	data->wheel.pos_y = V_RES - (h);
	printf("✅ Steering wheel sprites loaded (%dx%d)\n", w, h);
	return (0);
}

//	Get pixel color from wheel sprite
//	RETURN VALUES: color as integer, or CHROMA_KEY if out of bounds
static int	get_wheel_pixel(t_data *data, int frame, int x, int y)
{
	char	*pixel;
	int		color;

	if (x < 0 || x >= data->wheel.width || y < 0 || y >= data->wheel.height)
		return (CHROMA_KEY);
	if (!data->wheel.frame_addr[frame])
		return (CHROMA_KEY);
	pixel = data->wheel.frame_addr[frame] + (y * data->wheel.line_len
			+ x * (data->wheel.bpp / 8));
	color = *(unsigned int *)pixel;
	return (color);
}

//	Draw a single pixel of the wheel sprite if not chroma key
//	RETURN VALUES: void
static void	draw_wheel_pixel(t_data *data, int color, int screen_x,
		int screen_y)
{
	if (color != CHROMA_KEY && (color & 0x00FFFFFF) != CHROMA_KEY)
	{
		if (screen_x >= 0 && screen_x < H_RES
			&& screen_y >= 0 && screen_y < V_RES)
			draw_pixel(data, screen_x, screen_y, color);
	}
}

//	Draw the steering wheel sprite with chroma key transparency
//	RETURN VALUES: void
void	draw_wheel_sprite(t_data *data)
{
	int	x;
	int	y;
	int	color;

	if (!data->wheel.frames[data->wheel.current_frame])
		return ;
	y = 0;
	while (y < data->wheel.height)
	{
		x = 0;
		while (x < data->wheel.width)
		{
			color = get_wheel_pixel(data, data->wheel.current_frame, x, y);
			draw_wheel_pixel(data, color,
				data->wheel.pos_x + x,
				data->wheel.pos_y + y);
			x++;
		}
		y++;
	}
}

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
