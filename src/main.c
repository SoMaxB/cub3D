/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 19:48:03 by labia-fe          #+#    #+#             */
/*   Updated: 2025/10/14 19:58:11 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/cub3d.h"

int	main(int argc, char **argv)
{
	size_t	i = 1;

	
	if (argc > 1)
	{
		printf("tu si que eres un %s\n", argv[i]);
		i++;
		while (argv[i])
		{
			printf("y un %s también\n", argv[i]);
			i++;
		}
	}
	else
		printf("que soso ._.\n");
	return (0);
}