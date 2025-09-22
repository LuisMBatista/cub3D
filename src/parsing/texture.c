/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/19 21:48:08 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/22 13:15:42 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"


t_textures *texture_init(char *file)
{
	int fd;
	t_textures *tex;
	
	tex = init_textures();
	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		printf("Error opening file\n");
		exit (1);
	}
	path_setter(tex, fd);
	if (tex_check(tex))
	{
		printf("File bad format\n");
		return(free_textures(tex),close(fd),NULL);
	}
	return(tex);
}

void path_setter(t_textures *tex, int fd)
{
	char *line;

	while ((line = get_next_line(fd)))
	{
		if (line[0] == 'N' && line[1] == 'O')
			tex->NO = extract_path(line, "NO");
		else if (line[0] == 'S' && line[1] == 'O')
			tex->SO = extract_path(line, "SO");
		else if (line[0] == 'W' && line[1] == 'E')
			tex->WE = extract_path(line, "WE");
		else if (line[0] == 'E' && line[1] == 'A')
			tex->EA = extract_path(line, "EA");
		else if (line[0] == 'F')
			tex->floor = set_floor(line, 'F');
		else if (line[0] == 'C')
		{
			tex->roof = set_floor(line, 'C');
			free(line);
			break; // stop parsing after ceiling
		}
		
		free(line);
	}
}

char *extract_path(char *line, char *id)
{
	size_t id_len = ft_strlen(id);
	char *path;
	size_t len;
	
	if (ft_strncmp(line, id, id_len) != 0 || !ft_isspace(line[id_len]))
		return NULL;
	const char *p = line + id_len;
	
	while (*p && ft_isspace(*p))
		p++;
	if (*p == '\0')
		return NULL; // no path
	path = ft_strdup(p);
	if (!path)
		return NULL;
	len = ft_strlen(path);
	while (len > 0 && ft_isspace(path[len - 1]))
		path[--len] = '\0';
	if (!check_file(path))
		return(printf("Invalid Path"),NULL);
	return path;
}

bool check_file(const char *path)
{
	int fd;

	if (access(path, R_OK) == -1)
	{
		perror("File access error");
		return 0;
	}
	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		perror("File open error");
		return 0;
	}
	close(fd);
	return 1;
}

int *set_floor(char *line, char id)
{
	int *rgb;
	char *p = line;
	int i = 0;

	rgb = malloc(sizeof(int) * 3);
	if (!rgb)
		return NULL;
	if (*p == id)
		p++;
	while (*p && ft_isspace(*p))
		p++;
	while (*p)
	{
		if (i >= 3)
			return (free(rgb),printf("File not right: too many numbers\n"),NULL);
		if (!(*p >= '0' && *p <= '9'))
			return (free(rgb),printf("File not right: expected number\n"),NULL);
		rgb[i] = ft_atoi(p);
		while (*p && (*p >= '0' && *p <= '9'))
			p++;
		if (*p == ',')
			p++;
		while (*p && ft_isspace(*p))
			p++;
		i++;
	}
	if (i != 3)
		return (free(rgb),printf("File not right: few numbers\n"),NULL);
	return rgb;
}

bool tex_check(t_textures *tex)
{
		if (tex->NO == NULL)
			return true;
		if (tex->roof == NULL)
			return true;
		if (tex->EA == NULL)
			return true;
		if (tex->SO == NULL)
			return true;
		if (tex->WE == NULL)
			return true;
		if (tex->floor == NULL)
			return true;
		return false;
}

t_textures *init_textures(void)
{
	t_textures *tex;

	tex = malloc(sizeof(t_textures));
	if (!tex)
	{
		ft_putstr_fd("Error\nFile not right\n",STDERR_FILENO); //pode sair
		exit(EXIT_FAILURE);
	}

	tex->NO = NULL;
	tex->SO = NULL;
	tex->WE = NULL;
	tex->EA = NULL;
	tex->roof = NULL;
	tex->floor = NULL;

	return tex;
}
