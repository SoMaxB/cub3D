/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/30 19:45:36 by labia-fe          #+#    #+#             */
/*   Updated: 2025/12/02 20:50:04 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Only moves the camera when the game starts
//	RETURN VALUES: whatever the function mouse_move returns
int	mouse_move_manager(int x, int y, t_data *data)
{
	(void)x;
	(void)y;
	if (data->game_state != STATE_PLAYING)
		return (0);
	return (mouse_move(x, y, data));
}

//	Frees all nodes in a texture list
void	free_texture_list(void *mlx, t_texture_node *list)
{
	t_texture_node	*current;
	t_texture_node	*next;

	current = list;
	while (current)
	{
		next = current->next;
		if (mlx && current->img)
			mlx_destroy_image(mlx, current->img);
		if (current->path)
			free(current->path);
		free(current);
		current = next;
	}
}

//	Frees an array of allocated pointers
void	free_mtrx(char **mtrx)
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
