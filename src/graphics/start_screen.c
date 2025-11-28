/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_screen.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 04:23:00 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/29 00:30:28 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

void    draw_start_screen(t_data *data)
{
    if (!data->start_screen_img)
    {
        int w, h;
        data->start_screen_img = mlx_xpm_file_to_image(data->mlx, 
            "./textures/start_screen.xpm", &w, &h);
        if (!data->start_screen_img)
        {
            ft_putstr_fd("Error\nFailed to load start screen\n", 2);
            return;
        }
    }
    mlx_put_image_to_window(data->mlx, data->window, 
        data->start_screen_img, 0, 0);
}

//	Draw countdown screen (3, 2, 1, GO!)
void	draw_countdown_screen(t_data *data)
{
	int		center_x;
	int		center_y;
	char	*text;

	center_x = H_RES / 2 - 100;
	center_y = V_RES / 2 - 100;
	if (data->countdown > 0)
	{
		text = ft_itoa(data->countdown);
		ft_countdown(data, center_x, center_y - 50, text);
		free(text);
	}
	else
		ft_countdown(data, center_x, center_y - 50, "GO!");
}
