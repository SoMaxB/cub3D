/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_loop.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 21:08:36 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/02 21:09:53 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Handles the countdown state
void	countdown_loop(t_data *data, double time_diff)
{
	process_movement(data);
	draw_image(data);
	draw_countdown_screen(data);
	data->countdown_timer -= time_diff;
	if (data->countdown_timer <= 0)
	{
		data->countdown--;
		if (data->countdown < 0)
			data->game_state = STATE_PLAYING;
		else
			data->countdown_timer = 1.0;
	}
	ft_counter(data, H_RES - 120, V_RES - 120, 0);
}

//	Handles the gameplay state
void	gameplay_loop(t_data *data)
{
	process_movement(data);
	data->config.anim_frame++;
	if (data->config.anim_frame >= data->config.anim_speed)
	{
		data->config.anim_frame = 0;
		update_animation(data);
	}
	update_wheel_frame(data);
	draw_image(data);
	mlx_string_put(data->mlx, data->window, 1870, 47, 0xFFFFFF,
		data->fps_count);
	ft_counter(data, H_RES - 120, V_RES - 120, get_speed(data));
}

//	Updates FPS counter every second
void	get_fps(t_data *data, struct timeval *cur, int *fps)
{
	free(data->fps_count);
	data->start_time.tv_sec = cur->tv_sec;
	data->fps_count = ft_itoa(*fps);
	*fps = 0;
}

//	Main loop - handles game states
//	RETURN VALUE: always 0
int	draw_loop(t_data *data)
{
	static int		fps = 0;
	struct timeval	cur;
	static double	last_time = 0;
	double			current_time;
	double			time_diff;

	gettimeofday(&cur, NULL);
	current_time = cur.tv_sec + cur.tv_usec / 1000000.0;
	if (last_time == 0)
		last_time = current_time;
	time_diff = current_time - last_time;
	last_time = current_time;
	if (data->game_state == STATE_START_SCREEN)
		draw_start_screen(data);
	else if (data->game_state == STATE_COUNTDOWN)
		countdown_loop(data, time_diff);
	else if (data->game_state == STATE_PLAYING)
		gameplay_loop(data);
	fps++;
	if (data->game_state == STATE_PLAYING
		&& cur.tv_sec > data->start_time.tv_sec)
		get_fps(data, &cur, &fps);
	return (0);
}
