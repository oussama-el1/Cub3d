/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:23:28 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/28 22:39:53 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../gnl/get_next_line.h"
# include "../lib/libft.h"
# include <stdbool.h>
# include <fcntl.h>
# include <stdio.h>
# include <errno.h>
# include <string.h>
# include <math.h>
# include "../MLX42/include/MLX42/MLX42.h"

# define WIDTH 1920
# define HEIGHT 1080

# define MOVESPEED 0.09
# define ROTSPEED 0.06

#define INVALID_COLOR ((uint8_t)255)

# define X		0
# define Y		1

// In some header (e.g. cleanup.h)
#define ALLOC_MAP 1
#define ALLOC_TEXTURES 2
#define ALLOC_WINDOW 4
#define ALLOC_IMAGE 8
#define ALLOC_TEXS 16


typedef enum e_dir
{
	NO,
	SO,
	WE,
	EA,
}	t_dir;

typedef struct s_vector
{
	double	x;
	double	y;
}	t_vector;

typedef struct s_tex
{
	mlx_texture_t	*tex;
	uint8_t			*pixels;
	char			*path;
}	t_tex;

typedef struct s_raycast
{
	double		camera_x;
	t_vector	ray;
}	t_raycast;

typedef struct s_color
{
	uint8_t	r;
	uint8_t	g;
	uint8_t	b;
}	t_color;

typedef struct s_mlx
{
	mlx_t		*mlx_ptr;
	mlx_image_t	*img;
}	t_mlx;

typedef struct s_player
{
	t_vector	pos;
	t_vector	dir;
	t_vector	plane;
}	t_player;

typedef struct s_dda
{
	t_raycast	rcst;
	t_vector	delta_dist;
	t_vector	side_dist;
	int			map_x;
	int			map_y;
	int			step_x;
	int			step_y;
	double		perp_wall_dist;
	int			line_height;
	int			hit;
	int			side;
	int			draw_start;
	int			draw_end;
}	t_dda;

typedef struct s_info_text
{
	double	wall_hit_x;
	int		tex_h;
	int		tex_w;
	int		text_offset;
	int		tex_y;
	int		side;
	// here minimap
	unsigned int	map_width;
	unsigned int	map_height;
	unsigned int	x;
	unsigned int	y;
	int				keycode;
	int				keycode_move;
	int				keycode_rotate;
	int				keycode_sides;
	t_vector		pos_mini;
	double			rot;
	int				mouse_move;
	int				turn_direction;
	int				minimap_tile;
	uint32_t		alloc;
}	t_info_text;

typedef struct s_data
{
	t_mlx			mlx;
	int				**map_arr;
	t_tex			*texs;
	t_player		pl;
	t_dda			dda;
	t_color			floor;
	t_color			ceiling;
	t_info_text		text_info;
	int				config_count;
}	t_data;

typedef struct s_map
{
	t_list		*lines;
	char		**map;
	t_player	player;
	int			width;
	int			height;
	uint32_t	alloc;
}	t_map;

typedef struct s_game
{
	t_map		map;
	t_data		data;
}	t_game;


// cub_parsing
char		*skip_spaces(char *line);
bool		is_empty_line(const char *line);
void		free_split(char **arr);
int			ft_size(char **arr);
void		remove_newline(char **line);
bool		is_valid_number(char *str);
int			init_game(t_game *g);
int			parse_cub_file(const char *filepath, t_game *game);
bool		load_textures(t_game *game);
bool		parse_config_line(char *line, t_data *config);
bool		is_config_line(const char *line);
bool		parse_texture(char **splitted, char **texture_path);
bool		parse_color(char **splitted, t_color *color);
bool		parse_map_lines(int fd, char *first_line, t_map *map);
bool		pad_map_lines(t_map *map);
bool		validate_map(t_map *map);
bool		validate_file_ext(char *filename);
uint32_t	get_rgba(t_color color);
int			inherit_from_map(t_map *map, t_data *data);
int			cub_parse(int ac, char **av, t_game *game);

// clean
void	free_game(t_game *game);

// mlx
int		init_mlx(t_data *data, t_map map);

void	raycast(void *param);
void	dda_func(t_data *data);

void	move_shape(void *param);
void	move_back_and_forth(t_data *data, int keycode);
void	move_sideways(t_data *data, int keycode);
void	draw_text(t_data *data, int x);
bool	is_color_set(t_color color);

#endif
