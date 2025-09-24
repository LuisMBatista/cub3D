/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 15:06:25 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/24 16:39:06 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"


t_map *map_prep(char *file, t_index *index)
{
	t_map *map;
	int fd;
	
	map = m_struct_alloc();
	if (!map)
		return NULL;
	map->invalid = false;
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (NULL);
	map = map_validation( fd, map);

	if(map->invalid == true)
		return(map);
	fd = open(file, O_RDONLY);
	map = map_alloc(map, fd);
	if(!map_array_validation(map->map))
		map->invalid = true;
	if (!map->invalid)
	{
    	if (!validate_map_fill(map, index->pos))
			map->invalid = true;
	}
	print_map(map);
	return(map);
}

t_map *map_validation(int fd, t_map *map)
{
    char *line = get_next_line(fd,1);
    // skip non-map lines
    while (line && !map_line(line))
    {
        free(line);
        line = get_next_line(fd,0);
		printf("line:%s\n", line);
    }
    if (!line) // no map found
        return(map->invalid = true,map);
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
		line = get_next_line(fd, 0); 
	} 
	free(line); 
	close(fd); 
	map->map_length = size - 1;
	map->map_height = height;
	return;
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
	line = get_next_line(fd, 0);
	line = map_setup(fd, map, line);
	if (!line)
		return (NULL);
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
		line = get_next_line(fd, 0);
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
        line = get_next_line(fd, 0);
    }
    return line; // either NULL or first valid map line
}


bool map_line(char *line)
{
	int i;

	i = 0;
	
	while(line[i])
	{
		if(line[i] == '1' && line[i + 1] == '1' && line[i + 2] == '1' && line[i + 3] == '1')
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

t_map *m_struct_alloc(void)
{
    t_map *map;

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
static bool flood_fill_dfs(t_map *map, bool **visited, int y, int x)
{
    // Out-of-bounds: map invalid
	if (y < 0 || y >= map->map_height || x < 0 || x >= map->map_length)
		return false;

    // Already visited or wall: stop
    if (visited[y][x] || map->map[y][x] == '1')
        return true;

    // Void or space: invalid
    if (map->map[y][x] == ' ' || map->map[y][x] == '\0' || map->map[y][x] == '\n')
        return false;

    // Walkable cell: mark visited
    visited[y][x] = true;

    // Recurse; if any direction is invalid, propagate false immediately
    if (!flood_fill_dfs(map, visited, y-1, x)) return false;
    if (!flood_fill_dfs(map, visited, y+1, x)) return false;
    if (!flood_fill_dfs(map, visited, y, x-1)) return false;
    if (!flood_fill_dfs(map, visited, y, x+1)) return false;

    return true;
}

bool validate_map_fill(t_map *map, t_pos *start)
{
    // allocate visited mask
    bool **visited = malloc(sizeof(bool *) * map->map_height);
    if (!visited)
        return false;
    for (int i = 0; i < map->map_height; i++) {
        visited[i] = calloc(map->map_length, sizeof(bool));
        if (!visited[i]) {
            for (int j = 0; j < i; j++)
                free(visited[j]);
            free(visited);
            return false;
        }
    }
	if(!find_player_start(map, start))
		return false;
    bool ok = flood_fill_dfs(map, visited, start->y, start->x);
    // cleanup
	if (!ok)
    	printf("map invalid\n");
	else
    	printf("map valid\n");
    for (int i = 0; i < map->map_height; i++)
        free(visited[i]);
    free(visited);

    return ok;
}

bool find_player_start(t_map *map, t_pos *start)
{
    int found = 0;

    for (int y = 0; y < map->map_height; y++)
    {
        for (int x = 0; x < map->map_length; x++)
        {
            char c = map->map[y][x];
            if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
            {
                if (found == 0)
                {
                    start->y = y;
                    start->x = x;
                }
                found++;
            }
        }
    }

    // valid only if exactly one starting position
    return (found == 1);
}
