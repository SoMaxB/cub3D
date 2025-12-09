/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_list.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 03:23:11 by jorbarro          #+#    #+#             */
/*   Updated: 2025/12/09 20:41:52 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Creates a new texture node with the given path
//	RETURN VALUES: pointer to new node if OK, NULL if KO
t_texture_node	*create_texture_node(char *path)
{
	t_texture_node	*new_node;

	if (!path)
		return (NULL);
	new_node = malloc(sizeof(t_texture_node));
	if (!new_node)
		return (NULL);
	new_node->path = ft_strdup(path);
	if (!new_node->path)
		return (free(new_node), NULL);
	new_node->img = NULL;
	new_node->addr = NULL;
	new_node->next = NULL;
	return (new_node);
}

//	Adds a texture to the end of a list
//	RETURN VALUES: 0 if OK, 1 if KO
int	add_texture_to_list(t_texture_node **list, char *path)
{
	t_texture_node	*new_node;
	t_texture_node	*current;

	if (!list || !path)
		return (1);
	new_node = create_texture_node(path);
	if (!new_node)
		return (1);
	if (!*list)
		*list = new_node;
	else
	{
		current = *list;
		while (current->next)
			current = current->next;
		current->next = new_node;
	}
	return (0);
}

//	Removes trailing whitespace from texture path
//	RETURN VALUES: void
static void	trim_texture_path(char *path)
{
	int	len;

	if (!path)
		return ;
	len = ft_strlen(path);
	while (len > 0 && (path[len - 1] == ' ' || path[len - 1] == '\t' || path[len
				- 1] == '\n' || path[len - 1] == '\r'))
	{
		path[len - 1] = '\0';
		len--;
	}
}

//	Helper function to load a single texture and validate its size
//	RETURN VALUES: 0 if OK, 1 if KO
static int	load_texture_list_aux(t_texture_node *current, int w, int h)
{
	if (!current->img)
	{
		ft_putstr_fd("Error\nFailed to load texture: ", 2);
		ft_putstr_fd(current->path, 2);
		return (ft_putstr_fd("\n", 2), 1);
	}
	if (w != SPRITE_SIZE || h != SPRITE_SIZE)
	{
		ft_putstr_fd("Error\nTexture must be ", 2);
		ft_putnbr_fd(SPRITE_SIZE, 2);
		ft_putstr_fd("x", 2);
		ft_putnbr_fd(SPRITE_SIZE, 2);
		ft_putstr_fd(" pixels: ", 2);
		ft_putstr_fd(current->path, 2);
		return (ft_putstr_fd("\n", 2), 1);
	}
	return (0);
}

//	Loads all textures from a list into MLX images
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_texture_list(t_data *data, t_texture_node *list)
{
	t_texture_node	*current;
	int				w;
	int				h;

	if (!data || !list)
		return (1);
	current = list;
	while (current)
	{
		if (!current->path || !*(current->path))
			return (ft_putstr_fd("Error\nEmpty texture path in list\n", 2), 1);
		trim_texture_path(current->path);
		current->img = mlx_xpm_file_to_image(data->mlx, current->path, &w, &h);
		if (load_texture_list_aux(current, w, h) != 0)
			return (1);
		current->addr = mlx_get_data_addr(current->img, &data->config.tex_bpp,
				&data->config.tex_line_len, &data->config.tex_endian);
    if (!current->addr)
		{
			ft_putstr_fd("Error\nFailed to get texture data: ", 2);
			ft_putstr_fd(current->path, 2);
			return (ft_putstr_fd("\n", 2), 1);
		}
		current = current->next;
	}
	return (0);
}
