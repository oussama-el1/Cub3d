/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_cub3d.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/31 10:24:59 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 10:59:46 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BONUS_CUB3D_H
# define BONUS_CUB3D_H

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
# define FRAME_COUNT 15
# define IDLE_FRAME_INDEX 14
# define FIRE_FRAME_1 2
# define FIRE_FRAME_2 3
# define INVALID_COLOR -1

# define X		0
# define Y		1

// In some header (e.g. cleanup.h)
# define ALLOC_MAP 1
# define ALLOC_TEXTURES 2
# define ALLOC_WINDOW 4
# define ALLOC_IMAGE 8
# define ALLOC_TEXS 16
# define ALLOC_MAP_ARR 32
# define ALLOC_GUN 64

# define TILE_MMAP 25
# define MMAP_RADIUS 100

# define DOOR 5

typedef enum e_status
{
	CLOSED,
	OPEN,
	OPENING,
	CLOSING,
}	t_status;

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
	int	a;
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

typedef struct s_door
{
	mlx_texture_t	**assets;
	t_status		status;
	double			last_update_time;
	int				doors_count;
	int				c_frame;
}	t_door;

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
	int			door_hit;
	int			door_x;
	int			door_y;
	int			door_found;
	double		door_dist;
	int			door_side;
	int			side;
	int			draw_start;
	int			draw_end;
}	t_dda;

typedef struct s_info_text
{
	int				prev_x;
	int				curr_x;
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
	int				move;
	int				door;
	double			start_time;
	double			delta_time;
	bool			is_mouse_down;
	uint32_t		alloc;
	mlx_image_t		*map;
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

typedef struct s_gun
{
	mlx_image_t		**frames;
	int				frame_count;
	int				current;
	bool			shooting;
	int				frame_delay;
	int				timer;
}	t_gun;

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
	t_door			doors;
	t_info_text		text_info;
	bool			running;
	t_gun			gun;
	int				config_count;
	int				door_key_down;
}	t_game;

// cub_parsing
char		*skip_spaces(char *line);
bool		is_empty_line(const char *line);
void		free_split(char **arr);
int			ft_size(char **arr);
void		remove_newline(char **line);
bool		is_valid_number(char *str);
void		load_textures(t_game *game);
bool		texture_identifier(char *id);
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
bool		give_path(char **arr, char *line, t_game *game);
int			get_dir(char *line);
bool		is_map_closed(t_map *map);
bool		is_dir(char c);
bool		is_map_char(char c);

// clean
void		exit_game(void);
void		free_2dmap(void	**map, int max);
void		free_loaded_textures(t_game *data, int count, int door_count);
void		free_texs(t_tex *texs);
void		clear_gun_frames(t_game *game, int i);

// ini funcs
t_game		*init_game(void);
void		init_mlx(t_game *data);
t_game		*game_instance_manager(t_game *game);
void		load_gun_frames(t_game *game);

void		raycast(void *param);
void		dda_func(t_game *data);
void		move_shape(void *param);
void		draw_text(t_game *data, int x);
void		gun_rendering(t_game *game);
void		gun_animation(t_game *data);

t_vector	get_new_cord(t_game *data, int keycode);
int			can_move_to(t_game *data, double x, double y);
bool		is_color_set(t_color color);
uint8_t		get_alpha(double dist);
uint32_t	get_col(t_game *data, int texx, int texy);
double		get_time(void);
void		update_time(t_game *game);
char		*ft_strjoin_three(const char *prefix, int num, const char *suffix);

void		draw_pixel(mlx_image_t *img, int x, int y, uint32_t color);
void		draw_fov(t_game *game);
void		mini_map(t_game *game);
void		update_start_end_draw(t_game *data);
void		draw_limits(t_game *data, int x);
void		toggle_door(t_game *g);
void		update_door_animation(t_game *g);

void		check_bounds(t_game *data);
void		check_keys(t_game *data);
void		move_sideways(t_game *data, int keycode);
void		rotate_player(t_game *data, double angle);

#endif
