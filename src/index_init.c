/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 10:37:29 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/25 00:32:42 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

t_index	*init_index(void)
{
	t_index	*index;

	index = malloc(sizeof(t_index));
	if (!index)
		return (NULL);
	index->cub3d = NULL;
	index->textures = NULL;
	index->map = NULL;
	index->pos = malloc(sizeof(t_pos));
	index->pos->dir = NULL;
	index->pos->x = 5;
	index->pos->y = 5;
	index->cub3d = malloc(sizeof(t_cub3d));
	if (!index->cub3d)
	{
		free(index);
		return (NULL);
	}
	index->cub3d->mlx_connection = NULL;
	index->cub3d->mlx_win = NULL;
	index->cub3d->img = NULL;
	mlx_creation(index->cub3d);
	return (index);
}
