/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:15:08 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/13 17:23:43 by labia-fe         ###   ########.fr       */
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
			return (ft_putstr_fd("Error\\nInvalid color format\\n", 2), -1);
		if (line[i] == ',')
			comma_count++;
		i++;
	}
	if (comma_count != 2)
		return (ft_putstr_fd("Error\\nInvalid color format\\n", 2), -1);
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

//	Scans a string to find the textures and colors
//	RETURN VALUES:  0 if not found, 1 if found, 2 if error
static int	get_textures(t_config *config, char *line)
{
	if (ft_strnstr(line, "NO ", 3))
		return (config->no_texture = line + 3, 1);
	else if (ft_strnstr(line, "SO ", 3))
		return (config->so_texture = line + 3, 1);
	else if (ft_strnstr(line, "EA ", 3))
		return (config->ea_texture = line + 3, 1);
	else if (ft_strnstr(line, "WE ", 3))
		return (config->we_texture = line + 3, 1);
	else if (ft_strnstr(line, "F ", 2))
	{
		config->f_color = format_color_value(line + 2);
		if (config->f_color < 0)
			return (2);
		return (1);
	}
	else if (ft_strnstr(line, "C ", 2))
	{
		config->c_color = format_color_value(line + 2);
		if (config->c_color < 0)
			return (2);
		return (1);
	}
	return (0);
}

//	Checks the contents of the map file
//	RETURN VALUES: 0 if OK, 1 if KO
int	parse_file(t_data *data)
{
	int	i;
	int	count;

	i = -1;
	count = 0;
	while (data->config.file[++i])
		count += get_textures(&data->config, data->config.file[i]);
	if (count != MAP_ARGS)
		return (1);
	if (!data->config.file[MAP_ARGS])
		return (1);
	i = 0;
	while (data->config.file[MAP_ARGS][i]
		&& isspace(data->config.file[MAP_ARGS][i]))
		i++;
	if (data->config.file[MAP_ARGS][i] != '1')
		return (1);
	if (get_map(data, &data->config.file[MAP_ARGS]) != 0)
		return (1);
	return (0);
}

//	Reads the map file and stores it in memory
//	RETURN VALUES: 0 if OK, 1 if KO
int	validate_input(t_data *data, char *filename)
{
	int		fd;
	char	*file;

	if (!check_extension(filename, ".cub"))
		return (ft_putstr_fd("⚠️  Invalid file extension\n", 2), 1);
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
