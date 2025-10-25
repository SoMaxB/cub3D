/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:05:46 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/24 22:48:23 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Frees an array of allocated pointers 
void	free_mtrx(char	**mtrx)
{
	size_t	i;

	i = 0;
	while (mtrx[i])
	{
		free(mtrx[i]);
		mtrx[i] = NULL;
		i++;
	}
	free(mtrx);
}

//	Handles the window close event and frees resources
int	close_protocol(t_data *data)
{
	mlx_loop_end(data->mlx);
	destroy_textures(data);
	if (data->img)
		mlx_destroy_image(data->mlx, data->img);
	if (data->window)
		mlx_destroy_window(data->mlx, data->window);
	if (data->mlx)
	{
		mlx_destroy_display(data->mlx);
		free(data->mlx);
	}
	if (data->fps_count)
		free(data->fps_count);
	if (data->config.file)
		free_mtrx(data->config.file);
	return (exit(0), 0);
}
