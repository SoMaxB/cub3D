/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_textures.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/22 21:43:33 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/07 05:50:32 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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

//	Loads a single texture and validates it
//	RETURN VALUES: 0 if OK, 1 if KO
static int	load_single_texture(t_data *data, char *path, void **img)
{
	int	w;
	int	h;

	if (!path || !*path)
		return (ft_putstr_fd("Error\nEmpty texture path\n", 2), 1);
	trim_texture_path(path);
	*img = mlx_xpm_file_to_image(data->mlx, path, &w, &h);
	if (!*img)
	{
		ft_putstr_fd("Error\nFailed to load texture: ", 2);
		ft_putstr_fd(path, 2);
		return (ft_putstr_fd("\n", 2), 1);
	}
	if (w != SPRITE_SIZE || h != SPRITE_SIZE)
	{
		ft_putstr_fd("Error\nTexture must be ", 2);
		ft_putnbr_fd(SPRITE_SIZE, 2);
		ft_putstr_fd("x", 2);
		ft_putnbr_fd(SPRITE_SIZE, 2);
		ft_putstr_fd(" pixels: ", 2);
		ft_putstr_fd(path, 2);
		ft_putstr_fd("\n", 2);
		return (mlx_destroy_image(data->mlx, *img), *img = NULL, 1);
	}
	return (0);
}

//	Destroys all loaded textures
//	RETURN VALUES: void
void	destroy_textures(t_data *data)
{
	if (data->mlx && data->config.no_img)
		mlx_destroy_image(data->mlx, data->config.no_img);
	if (data->mlx && data->config.so_img)
		mlx_destroy_image(data->mlx, data->config.so_img);
	if (data->mlx && data->config.ea_img)
		mlx_destroy_image(data->mlx, data->config.ea_img);
	if (data->mlx && data->config.we_img)
		mlx_destroy_image(data->mlx, data->config.we_img);
	data->config.no_img = NULL;
	data->config.so_img = NULL;
	data->config.ea_img = NULL;
	data->config.we_img = NULL;
}

//	Loads all textures from XPM files
//	RETURN VALUES: 0 if OK, 1 if KO
int	load_textures(t_data *data)
{
	data->config.no_img = NULL;
	data->config.so_img = NULL;
	data->config.ea_img = NULL;
	data->config.we_img = NULL;
	if (load_single_texture(data, data->config.no_texture,
			&data->config.no_img) != 0)
		return (destroy_textures(data), 1);
	if (load_single_texture(data, data->config.so_texture,
			&data->config.so_img) != 0)
		return (destroy_textures(data), 1);
	if (load_single_texture(data, data->config.ea_texture,
			&data->config.ea_img) != 0)
		return (destroy_textures(data), 1);
	if (load_single_texture(data, data->config.we_texture,
			&data->config.we_img) != 0)
		return (destroy_textures(data), 1);
	data->config.no_addr = mlx_get_data_addr(data->config.no_img,
        &data->config.tex_bpp, &data->config.tex_line_len,
        &data->config.tex_endian);
    data->config.so_addr = mlx_get_data_addr(data->config.so_img,
        &data->config.tex_bpp, &data->config.tex_line_len,
        &data->config.tex_endian);
    data->config.ea_addr = mlx_get_data_addr(data->config.ea_img,
        &data->config.tex_bpp, &data->config.tex_line_len,
        &data->config.tex_endian);
    data->config.we_addr = mlx_get_data_addr(data->config.we_img,
        &data->config.tex_bpp, &data->config.tex_line_len,
        &data->config.tex_endian);
    
    data->config.tex_width = SPRITE_SIZE;
    data->config.tex_height = SPRITE_SIZE;
	printf("✅ Textures loaded successfully (%dx%d).\n", SPRITE_SIZE,
		SPRITE_SIZE);
	printf("   NO: %s\n", data->config.no_texture);
	printf("   SO: %s\n", data->config.so_texture);
	printf("   EA: %s\n", data->config.ea_texture);
	printf("   WE: %s\n", data->config.we_texture);
	return (0);
}
