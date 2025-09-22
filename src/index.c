/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 10:37:29 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/20 18:40:31 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

t_index *init_index(void)
{
	t_index *index = malloc(sizeof(t_index));
	if (!index)
		return NULL;
	index->cub3d = NULL;
	index->textures = NULL;
	index->map = NULL;

	index->cub3d = malloc(sizeof(t_cub3d));
	if (!index->cub3d)
	{
		free(index);
		return NULL;
	}
	index->cub3d->mlx_connection = NULL;
	index->cub3d->mlx_win = NULL;
	index->cub3d->img = NULL;
	mlx_creation(index->cub3d);
	index->textures = NULL;
	index->map = NULL;
	return index;
}
