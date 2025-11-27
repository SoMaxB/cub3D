/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_image.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 00:34:01 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/27 02:56:34 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void	draw_pixel(t_data *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

static void	draw_minimap(t_data *data)
{
	int	i;
	int	j;

	j = (V_RES / 50) + 1;
	while (j > (V_RES / 50) && j < ((V_RES / 50) + V_MINIMAP))
	{
		i = (H_RES / 50) + 1;
		while (i > (H_RES / 50) && i <= ((H_RES / 50) + H_MINIMAP))
		{
			draw_minimap_pixel(data, i, j);
			i++;
		}
		j++;
	}
}

void	draw_image(t_data *data)
{
	int	i;
	int	j;

	j = 0;
	while (j < V_RES)
	{
		i = 0;
		while (i < H_RES)
		{
			if (i > (H_RES / 50) && i < ((H_RES / 50) + H_MINIMAP) && j > (V_RES
					/ 50) && j < ((V_RES / 50) + V_MINIMAP))
				i += H_MINIMAP - 1;
			else if (j > (V_RES / 2))
				draw_pixel(data, i, j, data->config.f_color);
			else
				draw_pixel(data, i, j, data->config.c_color);
			i++;
		}
		j++;
	}
	if (data->game_state == STATE_PLAYING)
	{
		render_frame(data);
		draw_minimap(data);
		//draw_kart_sprite(data);
		draw_wheel_sprite(data);
		draw_fyou_sprite(data);
	}
	mlx_put_image_to_window(data->mlx, data->window, data->img, 0, 0);
}

//	Main loop - handles game states
//	RETURN VALUE: always 0
int	draw_loop(t_data *data)
{
	static int		fps = 0;
	struct timeval	cur;
	static double	last_time = 0;
	double			current_time;
	double			delta_time;

	gettimeofday(&cur, NULL);
	current_time = cur.tv_sec + cur.tv_usec / 1000000.0;
	if (last_time == 0)
		last_time = current_time;
	delta_time = current_time - last_time;
	last_time = current_time;
	if (data->game_state == STATE_START_SCREEN)
		draw_start_screen(data);
	else if (data->game_state == STATE_COUNTDOWN)
	{
		process_movement(data);
		draw_image(data);
		draw_countdown_screen(data);
		data->countdown_timer -= delta_time;
		if (data->countdown_timer <= 0)
		{
			data->countdown--;
			if (data->countdown < 0)
				data->game_state = STATE_PLAYING;
			else
				data->countdown_timer = 1.0;
		}
	}
	else if (data->game_state == STATE_PLAYING)
	{
		process_movement(data);
		data->config.anim_frame++;
		if (data->config.anim_frame >= data->config.anim_speed)
		{
			data->config.anim_frame = 0;
			update_animation(data);
		}
		update_wheel_frame(data);
		update_kart_frame(data);
		draw_image(data);
	}
	fps++;
	if (data->game_state == STATE_PLAYING
		&& cur.tv_sec > data->start_time.tv_sec)
	{
		free(data->fps_count);
		data->start_time.tv_sec = cur.tv_sec;
		data->fps_count = ft_itoa(fps);
		fps = 0;
	}
	mlx_string_put(data->mlx, data->window, 1870, 47, 0xFFFFFF,
		data->fps_count);
	return (0);
}
