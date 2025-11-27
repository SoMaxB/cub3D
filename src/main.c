/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:48:03 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/27 11:46:31 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

//	Handles key press events - marca la tecla como presionada
int	key_press(int keycode, t_data *data)
{
	if (keycode == XK_Escape)
		close_protocol(data);
	if (keycode == XK_f || keycode == XK_F)
	{
		toggle_fyou_sprite(data);
		return (0);
	}
	if (data->game_state == STATE_START_SCREEN)
	{
		if (keycode == XK_space)
		{
			data->game_state = STATE_COUNTDOWN;
			data->countdown = 3;
			data->countdown_timer = 1.0;
		}
		return (0);
	}
	// Solo permitir movimiento cuando estamos jugando
	//if (data->game_state != STATE_PLAYING)
	//	return (0);
	else if (keycode == XK_w || keycode == XK_W)
		data->keys.w = 1;
	else if (keycode == XK_s || keycode == XK_S)
		data->keys.s = 1;
	else if (keycode == XK_a || keycode == XK_A)
		data->keys.a = 1;
	else if (keycode == XK_d || keycode == XK_D)
		data->keys.d = 1;
	else if (keycode == XK_Left)
		data->keys.left = 1;
	else if (keycode == XK_Right)
		data->keys.right = 1;
	else if (keycode == XK_e || keycode == XK_E)
		data->keys.e = 1;
	return (0);
}

//	Handles key release events - marca la tecla como liberada
int	key_release(int keycode, t_data *data)
{
	if (keycode == XK_w || keycode == XK_W)
		data->keys.w = 0;
	else if (keycode == XK_s || keycode == XK_S)
		data->keys.s = 0;
	else if (keycode == XK_a || keycode == XK_A)
		data->keys.a = 0;
	else if (keycode == XK_d || keycode == XK_D)
		data->keys.d = 0;
	else if (keycode == XK_Left)
		data->keys.left = 0;
	else if (keycode == XK_Right)
		data->keys.right = 0;
	else if (keycode == XK_e || keycode == XK_E)
	{
		data->keys.e = 0;
		interact_with_door(data); // Activar al soltar la tecla
	}
	return (0);
}

//	Procesa el movimiento basándose en las teclas presionadas
void	process_movement(t_data *data)
{
	if (data->keys.w)
		move_forward(data);
	if (data->keys.s)
		move_backward(data);
	if (data->keys.a)
		move_left(data);
	if (data->keys.d)
		move_right(data);
	if (data->keys.left)
		rotate_left(data);
	if (data->keys.right)
		rotate_right(data);
	/* integrate velocity, apply friction and handle collisions */
	update_player_physics(data);
}

//	Initializes the MLX library and related structures
int	init_mlx(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
		return (ft_putstr_fd("Error\nMLX initialization failed\n", 2), 1);
	if (load_textures(data) != 0)
		return (close_protocol(data), 1);
	if (load_kart_sprites(data) != 0)
		return (close_protocol(data), 1);
	if (load_wheel_sprites(data) != 0)
		return (close_protocol(data), 1);
	if (load_fyou_sprite(data) != 0)
		return (close_protocol(data), 1);
	data->window = mlx_new_window(data->mlx, H_RES, V_RES, W_NAME);
	if (!data->window)
		return (ft_putstr_fd("Error\nWindow creation failed\n", 2),
			close_protocol(data), 1);
	data->img = mlx_new_image(data->mlx, H_RES, V_RES);
	if (!data->img)
		return (ft_putstr_fd("Error\nImage creation failed\n", 2),
			close_protocol(data), 1);
	data->addr = mlx_get_data_addr(data->img, &data->bits_per_pixel,
			&data->line_length, &data->endian);
	if (init_raycaster(data) != 0)
		return (ft_putstr_fd("Error\nRaycaster init failed\n", 2),
			close_protocol(data), 1);
	mlx_hook(data->window, 17, 0, close_protocol, data);
	mlx_hook(data->window, 2, 1L << 0, key_press, data);
	mlx_hook(data->window, 3, 1L << 1, key_release, data);
	mlx_hook(data->window, 6, 1L << 6, mouse_move, data);
	mlx_mouse_hide(data->mlx, data->window);
	mlx_loop_hook(data->mlx, draw_loop, data);
	return (0);
}

//	Main function, program entry point
int	main(int ac, char **av)
{
	t_data	data;

	if (ac != 2)
		return (ft_putstr_fd("Error\nUsage: ./cub3D <maps/map.cub>\n", 2), 2);
	init_data(&data);
	if (validate_input(&data, av[1]) != 0)
		return (ft_putstr_fd("Error\nFailed to read config file.\n", 2),
			close_protocol(&data), 1);
	if (init_mlx(&data) != 0)
		return (ft_putstr_fd("Error\nMLX initialization failed.\n", 2),
			close_protocol(&data), 1);
	gettimeofday(&data.start_time, NULL);
	data.fps_count = ft_itoa(0);
	mlx_loop(data.mlx);
	return (0);
}
