/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_allocation.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:06:25 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/24 23:37:47 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

t_map	*m_struct_alloc(void)
{
	t_map	*map;

	map = malloc(sizeof(t_map));
	if (!map)
		return (NULL);
	map->map_length = 0;
	map->map_height = 0;
	map->invalid = false;
	map->map = NULL;
	map->invalid = false;
	return (map);
}

char	*map_setup(int fd, t_map *map, char *line)
{
	map->map = malloc(sizeof(char *) * (map->map_height + 1));
	if (!map->map)
		return (NULL);
	while (line && !map_line(line))
	{
		free(line);
		line = get_next_line(fd, 0);
	}
	return (line);
}

void	print_map(t_map *map)
{
	int	i;

	i = 0;
	while (map->map[i])
	{
		printf("%s\n", map->map[i]);
		i++;
	}
}

t_map	*map_alloc(t_map *map, int fd)
{
	char	*line;
	int		len;
	int		height;

	height = 0;
	line = get_next_line(fd, 0);
	line = map_setup(fd, map, line);
	while (line && height < map->map_height)
	{
		map->map[height] = malloc(sizeof(char) * (map->map_length + 1));
		if (!map->map[height])
			return (NULL);
		len = -1;
		while (++len < map->map_length
			&& line[len] != '\0' && line[len] != '\n')
			map->map[height][len] = line[len];
		while (len < map->map_length)
			map->map[height][len++] = ' ';
		map->map[height][len] = '\0';
		free(line);
		line = get_next_line(fd, 0);
		height++;
	}
	map->map[height] = NULL;
	return (map);
}

t_map	*map_prep(char *file, t_index *index)
{
	t_map	*map;
	int		fd;

	map = m_struct_alloc();
	if (!map)
		return (NULL);
	map->invalid = false;
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (NULL);
	map = map_validation(fd, map);
	if (map->invalid == true)
		return (map);
	fd = open(file, O_RDONLY);
	map = map_alloc(map, fd);
	if (!map_array_validation(map->map))
		map->invalid = true;
	if (!map->invalid)
	{
		if (!validate_map_fill(map, index->pos))
			map->invalid = true;
	}
	print_map(map);
	return (map);
}
