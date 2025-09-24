/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lumiguel <lumiguel@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 15:12:04 by lumiguel          #+#    #+#             */
/*   Updated: 2025/09/24 23:22:48 by lumiguel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H


# define M_PI 3.14159265358979323846
# include <stdlib.h>
# include <unistd.h>
# include <stdbool.h>
# include <math.h>
# include "mlx.h"
# include "mlx_int.h"
# include "libft.h"
# include "get_next_line.h"
# include "ft_printf.h"

# define WIDTH 800
# define HEIGHT 800

typedef struct s_cub3d
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	void	*mlx_win;
	void	*mlx_connection;
}	t_cub3d;

typedef struct s_textures
{
	char	*NO;
	char	*SO;
	char	*WE;
	char	*EA;
	int		*roof;
	int		*floor;
	bool	invalid;
}	t_textures;

typedef struct s_map
{
	int		map_length;
	int		map_height;
	char	**map;
	bool	invalid;
}	t_map;

typedef struct s_pos {
    int x;
    int y;
    char *dir;
} t_pos;

typedef struct s_index
{
	t_cub3d		*cub3d;
	t_map		*map;
	t_textures	*textures;
	t_pos		*pos;
}	t_index;


void	mlx_creation(t_cub3d *img);
void	mlx_creation2(t_cub3d *img);
int		handle_key(int keycode,t_index *index);
int		handle_closing(t_index *index);
t_index *init_index(void);

//arguments
bool	arg_validation(int argc, char **argv);
t_textures	*texture_init(char *file);
char		*extract_path(char *line, char *id, t_textures *tex);
void		path_setter(t_textures *tex, int fd);
t_textures	*init_textures(void);
bool	map_line(char *line);
bool	validate_map_fill(t_map *mapa, t_pos *player);
bool	find_player_start(t_map *map, t_pos *start);

//cleanup
void	free_index(t_index *index);
void 	clean_exit(t_index *index);
void	free_map(t_map *map);
void	free_textures(t_textures *tex);
void	error_file(void);
bool	tex_check(t_textures *tex);
bool	map_array_validation(char **array);
bool	validate_map_fill(t_map *map, t_pos *start);
void	free_pos(t_pos *pos);
void 	bool_array_clean(bool **visited, int map_height);


//error handling
void	ft_putstr_fd(char *s, int fd);

//map 
t_map	*map_prep(char *file, t_index *index);
t_map	*map_validation( int fd, t_map *map);
void	get_size(int fd, char *line, t_map *map);
t_map	*map_alloc(t_map *map, int fd);
void	print_map(t_map *map);
char	*map_setup(int fd, t_map *map, char *line);
int		*set_floor(char *line, char id);
bool	check_file(const char *path);
t_map	*m_struct_alloc(void);

#endif
