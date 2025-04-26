/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:23:28 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/04/26 06:02:31 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../gnl/get_next_line.h"
# include "../libft/libft.h"
# include <stdbool.h>
# include <fcntl.h>
# include <stdio.h>
# include <errno.h>
# include <string.h>
# include "../MLX42/include/MLX42/MLX42.h"

# define WIdTH 8000225
# define HEIGHT 600

typedef struct s_color
{
	int	r;
	int	g;
	int	b;
}	t_color;

typedef struct s_config
{
	char			*n_texture;
	char			*s_texture;
	char			*w_texture;
	char			*e_texture;
	mlx_texture_t	*n_texture_ptr;
	mlx_texture_t	*s_texture_ptr;
	mlx_texture_t	*w_texture_ptr;
	mlx_texture_t	*e_texture_ptr;
	t_color			floor_color;
	t_color			ceiling_color;
	int				config_count;
}	t_config;

typedef struct s_map
{
	char	**lines;
	int		width;
	int		height;
	int		p_x;
	int		p_y;
	char	p_dir;
}	t_map;

typedef struct s_game
{
	t_map			map;
	t_config		config;
	mlx_t			*mlx;
	mlx_image_t		*img;
}	t_game;

char	*skip_spaces(char *line);
bool	is_empty_line(const char *line);
void	free_split(char **arr);
int		ft_size(char **arr);
void	remove_newline(char **line);
bool	is_valid_number(char *str);

int		parse_cub_file(const char *filepath, t_game *game);

bool	parse_config_line(char *line, t_config *config);
bool	is_config_line(const char *line);

bool	parse_texture(char **splitted, char **texture_path);
bool	parse_color(char **splitted, t_color *color);

bool	start_map_parsing(char *line);
bool	parse_map_lines(int fd, char *first_line, t_map *map);
bool	add_map_line(t_map *map, char *line);

bool	pad_map_lines(t_map *map);
bool	validate_map(t_map *map);
bool	is_map_char(char c);
bool	is_map_closed(t_map *map);
bool	find_player(t_map *map);

// mlx
void	delete_textures(t_game *game);
bool	init_mlx(t_game *game);


#endif
