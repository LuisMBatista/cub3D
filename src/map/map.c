/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:06:25 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/24 23:40:13 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

t_map	*map_validation(int fd, t_map *map)
{
	char	*line;

	line = get_next_line(fd, 1);
	while (line && !map_line(line))
	{
		free(line);
		line = get_next_line(fd, 0);
	}
	if (!line)
		return (map->invalid = true, map);
	get_size(fd, line, map);
	return (map);
}

void	get_size(int fd, char *line, t_map *map)
{
	size_t	size;
	int		height;

	height = 0;
	size = ft_strlen(line);
	while (line)
	{
		if (ft_strlen(line) > size)
			size = ft_strlen(line);
		height++;
		free(line);
		line = get_next_line(fd, 0);
	}
	free(line);
	close(fd);
	map->map_length = size - 1;
	map->map_height = height;
	return ;
}

bool	valid_map_char(char c)
{
	return (c == '1' || c == '0' || c == 'N'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

bool	map_line(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] == '1' && line[i + 1] == '1')
			return (true);
		i++;
	}
	return (false);
}

bool	map_array_validation(char **array)
{
	int	flag;
	int	lenght;
	int	height;

	height = 0;
	while (array[height])
	{
		flag = 0;
		lenght = 0;
		while (array[height][lenght])
		{
			if (array[height][lenght] != ' ' && array[height][lenght] != '\0')
				flag = 1;
			lenght++;
		}
		if (flag == 0)
			return (false);
		height++;
	}
	return (true);
}
