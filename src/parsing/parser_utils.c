/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 16:33:18 by labia-fe          #+#    #+#             */
/*   Updated: 2025/11/30 20:13:55 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

//	Checks if the filename has the given extension
//	RETURN VALUES: 1 if it is, 0 if not
int	check_extension(const char *filename, const char *extension)
{
	size_t	filename_len;
	size_t	extension_len;

	if (!filename || !extension)
		return (0);
	filename_len = ft_strlen(filename);
	extension_len = ft_strlen(extension);
	if (filename_len < extension_len)
		return (0);
	if (ft_strncmp(filename + filename_len - extension_len, extension,
			extension_len) == 0)
		return (1);
	return (0);
}

//	Validate color-format string: only digits, commas and whitespace,
//	RETURN VALUES: 0 if valid, -1 if invalid
static int	validate_color_format(char *line)
{
	int	i;
	int	comma_count;

	if (!line)
		return (-1);
	i = 0;
	comma_count = 0;
	while (line[i] && isspace((unsigned char)line[i]))
		i++;
	while (line[i])
	{
		if (!(ft_isdigit(line[i]) || line[i] == ','
				|| isspace((unsigned char)line[i])))
			return (ft_putstr_fd("Error\nInvalid color format\n", 2), -1);
		if (line[i] == ',')
			comma_count++;
		i++;
	}
	if (comma_count != 2)
		return (ft_putstr_fd("Error\nInvalid color format\n", 2), -1);
	return (0);
}

//	Transforms RGB color format into HEX color
//	RETURN VALUES: (int) HEX color value if OK, -1 if KO
int	format_color_value(char *line)
{
	int		r;
	int		g;
	int		b;
	int		result;
	char	**rgb;

	if (validate_color_format(line) != 0)
		return (-1);
	rgb = ft_split(line, ',');
	if (!rgb)
		return (perror("malloc issue"), -1);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (free_mtrx(rgb), -1);
	result = (r << 16) | (g << 8) | (b);
	free_mtrx(rgb);
	return (result);
}

//	Helper function to handle color parsing
//	(and the door thexture because of norminette limitations)
//	RETURN VALUES: 0 if not found, 1 if found, 2 if error
static int	get_colors(t_config *config, char *line)
{
	if (ft_strnstr(line, "DO ", 3))
	{
		if (add_texture_to_list(&config->door_textures, line + 3) != 0)
			return (2);
		return (1);
	}
	else if (ft_strnstr(line, "F ", 2))
	{
		if (config->f_color != 0)
			return (0);
		config->f_color = format_color_value(line + 2);
		if (config->f_color < 0)
			return (2);
		return (1);
	}
	else if (ft_strnstr(line, "C ", 2))
	{
		if (config->c_color != 0)
			return (0);
		config->c_color = format_color_value(line + 2);
		if (config->c_color < 0)
			return (2);
		return (1);
	}
	return (0);
}

//	Scans a string to find the textures and colors
//	Now adds textures to linked lists instead of storing single string
//	RETURN VALUES:  0 if not found, 1 if found, 2 if error
int	get_textures(t_config *config, char *line)
{
	if (ft_strnstr(line, "NO ", 3))
	{
		if (add_texture_to_list(&config->no_textures, line + 3) != 0)
			return (2);
		return (1);
	}
	else if (ft_strnstr(line, "SO ", 3))
	{
		if (add_texture_to_list(&config->so_textures, line + 3) != 0)
			return (2);
		return (1);
	}
	else if (ft_strnstr(line, "EA ", 3))
	{
		if (add_texture_to_list(&config->ea_textures, line + 3) != 0)
			return (2);
		return (1);
	}
	else if (ft_strnstr(line, "WE ", 3))
	{
		if (add_texture_to_list(&config->we_textures, line + 3) != 0)
			return (2);
		return (1);
	}
	return (get_colors(config, line));
}
