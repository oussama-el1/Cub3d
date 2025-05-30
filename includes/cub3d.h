/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:23:28 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 22:26:13 by oel-hadr         ###   ########.fr       */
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
# include <limits.h>
# include "../MLX42/include/MLX42/MLX42.h"

# define WIDTH 1400
# define HEIGHT 800
# define PI 3.14159265358979323846
# define TILE 32
# define MOVE_SPEED 2
# define ROTATION_SPEED 0.02
# define PLAYER_SIZE 10
# define FOV 60 * (PI / 180)
# define RAY_WIDTH 1
# define NUM_RAYS (WIDTH / RAY_WIDTH)
# define SCALE 1

enum WallOrientation {
	NORTH, SOUTH, EAST, WEST
};


typedef struct s_point {
	float	x;
	float	y;
} t_point;

typedef struct s_stripe
{
	float			step;
	float			tex_y;
	int				tex_x;
	int				start;
	int				end;
	mlx_texture_t	*tex;
}	t_stripe;

typedef struct s_line
{
	float	x;
	float	y;
	float	x_inc;
	float	y_inc;
	int		steps;
}	t_line;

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

typedef struct s_player
{
	float			x;
	float			y;
	float			a;
	float			dx;
	float			dy;
	char			dir;
}	t_player;

typedef struct s_map
{
	t_list		*lines;
	char		**map;
	int			width;
	int			height;
	t_player	player;
}	t_map;


typedef struct s_hit {
	float	hit_x;
	float	hit_y;
	float	distance;
	bool	is_vertical;
	bool	is_horizontal;
} t_hit;

typedef struct s_ray {
	int		id;
	int		wall_dir;
	float	angle;
	float	corrected_d;
	t_hit	hit;
} t_ray;

typedef struct s_game
{
	t_map			map;
	t_config		config;
	mlx_t			*mlx;
	mlx_image_t		*img;
	t_ray			rays[NUM_RAYS];
	mlx_texture_t	*textures[4];
}	t_game;

char	*skip_spaces(char *line);
bool	is_empty_line(const char *line);
void	free_split(char **arr);
int		ft_size(char **arr);
void	remove_newline(char **line);
bool	is_valid_number(char *str);
void	init_game(t_game *g);

int		parse_cub_file(const char *filepath, t_game *game);

bool	load_textures(t_game *game);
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
void	key_hook(void *param);

void	cast_rays(t_game *game);
void	render_walls(t_game *game);
void	draw_column(t_game *game, int wall_height, int id);

void	clear_image(t_game *game, uint32_t color);

uint8_t		get_alpha(t_game *game, int id);
uint32_t	get_color(int r, int g, int b, int alpha);

int	check_h_hit(t_game *game, int facing_down, int x, int y);
t_hit	horizontal_intersection(t_game *game, int rayId,
			int facing_down, int facing_left);
t_hit	vertical_intersection(t_game *game, int rayId,
			int facing_down, int facing_left);
void	render_graphics(void *game);

#endif
