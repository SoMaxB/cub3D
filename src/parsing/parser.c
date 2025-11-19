/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:15:08 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/18 05:15:19 by jorbarro         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:15:08 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/18 XX:XX:XX by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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
//	RETURN VALUES: 0 if not found, 1 if found, 2 if error
static int	get_colors(t_config *config, char *line)
{
	if (ft_strnstr(line, "F ", 2))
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
static int	get_textures(t_config *config, char *line)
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

//	Counts minimum required elements (at least 1 texture per direction)
//	RETURN VALUES: 0 if all required elements exist, 1 if missing elements
static int	validate_required_elements(t_config *config)
{
	if (!config->no_textures)
		return (ft_putstr_fd("Error\nMissing NO texture\n", 2), 1);
	if (!config->so_textures)
		return (ft_putstr_fd("Error\nMissing SO texture\n", 2), 1);
	if (!config->ea_textures)
		return (ft_putstr_fd("Error\nMissing EA texture\n", 2), 1);
	if (!config->we_textures)
		return (ft_putstr_fd("Error\nMissing WE texture\n", 2), 1);
	return (0);
}

//	Checks if a line is empty or only whitespace
//	RETURN VALUES: 1 if empty, 0 if not
static int	is_empty_line(char *line)
{
	int	i;

	if (!line)
		return (1);
	i = 0;
	while (line[i])
	{
		if (!isspace((unsigned char)line[i]))
			return (0);
		i++;
	}
	return (1);
}

//	Checks the contents of the map file
//	RETURN VALUES: 0 if OK, 1 if KO
int	parse_file(t_data *data)
{
	int	i;
	int	j;
	int	result;

	i = -1;
	while (data->config.file[++i])
	{
		if (is_empty_line(data->config.file[i]))
			continue ;
		result = get_textures(&data->config, data->config.file[i]);
		if (result == 2)
			return (1);
		if (result == 0)
			break ;
	}
	if (validate_required_elements(&data->config) != 0)
		return (1);
	if (!data->config.file[i])
		return (1);
	j = 0;
	while (data->config.file[i][j] && isspace(data->config.file[i][j]))
		j++;
	if (data->config.file[i][j] != '1')
		return (1);
	if (get_map(data, &data->config.file[i]) != 0)
		return (1);
	return (0);
}

//	Reads the map file and stores it in memory
//	RETURN VALUES: 0 if OK, 1 if KO
int	validate_input(t_data *data, char *filename)
{
	int		fd;
	char	*file;

	file = ft_calloc(BUFFER_SIZE, sizeof(char));
	if (!file)
		return (1);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (1);
	if (read(fd, file, BUFFER_SIZE) <= 0)
		return (1);
	data->config.file = ft_split(file, '\n');
	free(file);
	if (parse_file(data) != 0)
		return (1);
	return (0);
}
