/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   floor_roof.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 23:49:16 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/24 23:57:05 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	*set_floor(char *line, char id)
{
	int		*rgb;
	char	*p;
	int		i;

	i = 0;
	p = line;
	rgb = malloc(sizeof(int) * 3);
	if (!rgb)
		return (NULL);
	if (*p == id)
		p++;
	while (*p && ft_isspace(*p))
		p++;
	while (*p)
	{
		if (i >= 3)
			return (free(rgb), printf("File not right: too many numbers\n"), NULL);
		if (!(*p >= '0' && *p <= '9'))
			return (free(rgb), printf("File not right: expected number\n"), NULL);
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
		return (free(rgb), printf("File not right: few numbers\n"), NULL);
	return (rgb);
}
