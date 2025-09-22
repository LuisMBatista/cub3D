/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:06:25 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/22 18:05:26 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

t_map *map_prep(char *file)
{
	t_map *map;
	int fd;
	
	map = malloc(sizeof(t_map));
	map->invalid = false;
	if (!map)
		return NULL;
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (NULL);
	map = map_validation( fd, map);
	fd = open(file, O_RDONLY);
	map = map_alloc(map, fd);
	if(!map_array_validation(map->map))
		map->invalid = true;
	print_map(map);
	return(map);
}

t_map *map_validation(int fd, t_map *map)
{
    char *line = get_next_line(fd);

    // skip non-map lines
    while (line && !map_line(line))
    {
        free(line);
        line = get_next_line(fd);
    }

    if (!line) // no map found
        return NULL;

    // measure map dimensions
    get_size(fd, line, map);
    return map;
}


void get_size(int fd, char *line, t_map *map) 
{ 
	size_t size; 
	int height; 
	height = 0; 
	size= ft_strlen(line);
	
	while(line)
	{
		if (ft_strlen(line) > size) 
			size = ft_strlen(line); 
		height++; 
		free(line); 
		line = get_next_line(fd); 
	} 
	free(line); 
	close(fd); 
	map->map_length = size - 1;
	map->map_height = height; return;
}

bool	valid_map_char(char c)
{
	return (c == '1' || c == '0' || c == 'N'
		|| c == 'S' || c == 'E' || c == 'W' || c == ' ');
}

t_map *map_alloc(t_map *map, int fd)
{
	char *line;
	int len;
	int height;

	height = 0;
	line = get_next_line(fd);
	line = map_setup(fd, map, line);
	while (line && height < map->map_height)
	{
		map->map[height] = malloc(sizeof(char) * (map->map_length + 1));
		if (!map->map[height])
			return NULL;
		len = -1;
		while (++len < map->map_length && line[len] != '\0' && line[len] != '\n')
			map->map[height][len] = line[len];
		while (len < map->map_length)
			map->map[height][len++] = ' ';
		map->map[height][len] = '\0';
		free(line);
		line = get_next_line(fd);
		height++;
	}
	map->map[height] = NULL;
	return map;
}

void print_map(t_map *map)
{
	int i = 0;
	while (map->map[i])
	{
		
		printf("%s\n", map->map[i]);
		i++;
	}
}

char *map_setup(int fd, t_map *map, char *line)
{
    map->map = malloc(sizeof(char *) * (map->map_height + 1));
    if (!map->map)
        return NULL;

    while (line && !map_line(line))
    {
        free(line);
        line = get_next_line(fd);
    }
    return line; // either NULL or first valid map line
}


bool map_line(char *line)
{
	int i;

	i = 0;
	
	while(line[i])
	{
		if(line[i] == '1' && line[i + 1] == '1')
			return( true);
		i++;
	}
	return(false);
}


bool map_array_validation(char **array)
{
	int flag;
	int lenght;
	int height;
	
	height = 0;
	while(array[height])
	{
		flag = 0;
		lenght = 0;
		while(array[height][lenght])
		{
			if(array[height][lenght] != ' ' && array[height][lenght] != '\0')
				flag = 1;
			lenght++;
		}
		if (flag == 0)
			return (false);
		height++;
	}
	return(true);
}
