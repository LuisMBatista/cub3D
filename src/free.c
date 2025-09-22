/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 11:06:38 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/22 18:03:49 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void free_index(t_index *index)
{
	if (!index)
        return;
	if(index->cub3d)
	{
		free(index->cub3d);
		index->cub3d = NULL;
	}
}
void free_map(t_map *map)
{
	int i;

	if (!map)
		return;
	i = 0;
	if (map->map)
	{
		while (map->map[i])
		{
			free(map->map[i]);
			i++;
		}
		free(map->map);
	}
	free(map);
}

void clean_exit(t_index *index)
{
	if (!index || !index->cub3d)
		exit(1);

	mlx_destroy_image(index->cub3d->mlx_connection, index->cub3d->img);
	mlx_destroy_window(index->cub3d->mlx_connection, index->cub3d->mlx_win);
	mlx_destroy_display(index->cub3d->mlx_connection);
	
	if(index->cub3d->mlx_connection)
		free(index->cub3d->mlx_connection);
	index->cub3d->mlx_connection = NULL;
	
	if(index->textures)
		free_textures(index->textures);
	free_map(index->map);
	free(index->cub3d);
	index->cub3d = NULL;

	free(index);
	exit(0);
}

void free_textures(t_textures *tex)
{
	if (!tex)
		return;
	if(tex->EA)
		free(tex->EA);
	if(tex->NO)
		free(tex->NO);
	if(tex->SO)
		free(tex->SO);
	if(tex->WE)
		free(tex->WE);
	if(tex->floor)
		free(tex->floor);
	if(tex->roof)
		free(tex->roof);
	free(tex);
}
