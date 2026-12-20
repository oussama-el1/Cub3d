/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:23:28 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 09:17:54 by oel-hadr         ###   ########.fr       */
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
# include <sys/time.h>
# include "MLX42.h"

# define WIDTH 1920
# define HEIGHT 1080

# define MOVESPEED 4.2
# define ROTSPEED 0.05
# define COLLISION_RADIUS 0.2
# define MAX_DIST 10.0
# define MIN_ALPHA 50
# define MAX_ALPHA 255
# define INVALID_COLOR -1
# define X		0
# define Y		1

# define ALLOC_MAP 1
# define ALLOC_TEXTURES 2
# define ALLOC_WINDOW 4
# define ALLOC_IMAGE 8
# define ALLOC_TEXS 16
# define ALLOC_MAP_ARR 32

typedef enum e_dir
{
	NO,
	SO,
	WE,
	EA,
	DIR_N,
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
	int	r;
	int	g;
	int	b;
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
	double			wall_hit_x;
	int				tex_h;
	int				tex_w;
	int				text_offset;
	int				tex_y;
	int				side;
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
	int				turn_dir;
	int				minimap_tile;
	int				move;
	uint32_t		alloc;
	double			start_time;
	double			delta_time;
}	t_info_text;

typedef struct s_map
{
	t_list			*lines;
	char			**map;
	t_player		player;
	int				width;
	int				height;
	int				config_count;
	struct s_game	*game;
}	t_map;

typedef struct s_game
{
	t_map			map;
	t_mlx			mlx;
	int				**map_arr;
	t_tex			*texs;
	t_player		pl;
	t_dda			dda;
	t_color			floor;
	t_color			ceiling;
	t_info_text		text_info;
	bool			running;
}	t_game;

// cub_parsing
char		*skip_spaces(char *line);
bool		is_empty_line(const char *line);
void		free_split(char **arr);
int			ft_size(char **arr);
void		remove_newline(char **line);
bool		is_valid_number(char *str);
void		load_textures(t_game *game);
bool		parse_config_line(char *line, t_game *config);
bool		is_config_line(const char *line);
bool		parse_color(char **splitted, t_color *color);
void		parse_map_lines(int fd, char *first_line, t_map *map);
bool		pad_map_lines(t_map *map);
void		validate_map(t_map *map);
bool		validate_file_ext(char *filename);
uint32_t	get_rgba(t_color color);
void		inherit_from_map(t_game *data);
t_game		*cub_parse(int ac, char **av);
bool		give_path(char **arr, t_game *game);
int			get_dir(char *line);
bool		is_dir(char c);
bool		is_map_char(char c);

// clean
void		exit_game(void);
void		free_2dmap(void	**map, int max);
void		free_loaded_textures(t_game *data, int count);
void		free_texs(t_tex *texs);

// ini funcs
t_game		*init_game(void);
void		init_mlx(t_game *data);
t_game		*game_instance_manager(t_game *game);

void		raycast(void *param);
void		dda_func(t_game *data);
void		move_shape(void *param);
void		draw_text(t_game *data, int x);

// utils ~ helpers
t_vector	get_new_cord(t_game *data, int keycode);
int			can_move_to(t_game *data, double x, double y);
bool		is_color_set(t_color color);
uint8_t		get_alpha(double dist);
uint32_t	get_col(t_game *data, int texx, int texy);
double		get_time(void);
void		update_time(t_game *game);

#endif
