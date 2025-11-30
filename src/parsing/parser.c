/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:15:08 by jorbarro          #+#    #+#             */
/*   Updated: 2025/11/30 20:11:57 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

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
	while (data->config.file[i] && is_empty_line(data->config.file[i]))
		i++;
	if (!data->config.file[i])
		return (ft_putstr_fd("Error\nNo map found\n", 2), 1);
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

	if (!check_extension(filename, ".cub"))
		return (ft_putstr_fd("⚠️  Invalid file extension\n", 2), 1);
	file = ft_calloc(BUFFER_SIZE, sizeof(char));
	if (!file)
		return (1);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (free(file), 1);
	if (read(fd, file, BUFFER_SIZE) <= 0)
		return (close(fd), free(file), 1);
	close(fd);
	data->config.file = ft_split(file, '\n');
	free(file);
	if (!data->config.file)
		return (1);
	if (parse_file(data) != 0)
		return (1);
	return (0);
}
