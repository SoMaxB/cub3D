/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: labia-fe <labia-fe@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/15 19:15:08 by jorbarro          #+#    #+#             */
/*   Updated: 2025/10/16 01:30:10 by labia-fe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3d.h"

int	format_color_value(char *line)
{
	(void)line;
	// esta funcion limpia la mielda y convierte un "23,69,243" en 0x1745f3
	return (69);// nice
}

int	get_textures(t_config *config, char *line)
{
	if (ft_strnstr(line, "NO ", 3))
		return (config->no_texture = line, 1);
	else if (ft_strnstr(line, "SO ", 3))
		return (config->so_texture = line, 1);
	else if (ft_strnstr(line, "EA ", 3))
		return (config->ea_texture = line, 1);
	else if (ft_strnstr(line, "WE ", 3))
		return (config->we_texture = line, 1);
	else if (ft_strnstr(line, "F ", 2))
		return (config->f_color = format_color_value(line), 1);
	else if (ft_strnstr(line, "C ", 2))
		return (config->c_color = format_color_value(line), 1);
	return (0);
}

int	parse_file(t_config *config)
{
	int	i;
	int	count;

	i = -1;
	count = 0;
	while (config->file[++i])
		count += get_textures(config, config->file[i]);
	if (count != 6)
		return (1);
	i = 0;
	while (config->file[6][i] && isspace(config->file[6][i]))
		i++;
	if (config->file[6][i] != '1')
		return (1);
	return (0);
}

int	validate_input(char *filename, t_config *config)
{
	int		fd;
	char	*file;

	file = malloc((sizeof(char) * BUFFER_SIZE));
	if (!file)
		return (1);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (1);
	if (read(fd, file, BUFFER_SIZE) <= 0)
		return (1);
	config->file = ft_split(file, '\n');
	for (int i = 0; config->file[i]; i++)		//	impresión del mapa para debuggear
		ft_putstr_fd(config->file[i], 1), ft_putchar_fd('\n', 1);
	if (parse_file(config) != 0)
		return (1);
	return (0);
}
