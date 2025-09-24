/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_press.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 10:59:38 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/25 00:26:06 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	handle_key(int keycode, t_index *index)
{
	if (keycode == 65307)
		clean_exit(index);
	return (0);
}

int	handle_closing(t_index *index)
{
	clean_exit(index);
	return (0);
}
