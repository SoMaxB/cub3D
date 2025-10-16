/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_1.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 15:05:46 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/16 16:11:52 by labia-fe         ###   ########.fr       */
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
