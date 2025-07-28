/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   load_gun_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 09:28:02 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 09:49:17 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static mlx_texture_t	*load_texture_or_exit(char *path,
	t_game *game, int index)
{
	mlx_texture_t	*tex;

	tex = mlx_load_png(path);
	if (!tex)
	{
		free(path);
		clear_gun_frames(game, index);
		exit_game();
	}
	return (tex);
}

static void	init_gun_frame(t_game *game, int i)
{
	char			*name;
	mlx_texture_t	*tex;
	int				x;
	int				y;

	name = ft_strjoin_three("./textures/gun/gun_", i, ".png");
	if (!name)
	{
		perror("Error : failed to build path");
		clear_gun_frames(game, i);
		exit_game();
	}
	tex = load_texture_or_exit(name, game, i);
	game->gun.frames[i] = mlx_texture_to_image(game->mlx.mlx_ptr, tex);
	mlx_delete_texture(tex);
	free(name);
	if (!game->gun.frames[i])
		(clear_gun_frames(game, i), exit_game());
	x = (game->mlx.mlx_ptr->width / 2) - (game->gun.frames[i]->width / 2);
	y = game->mlx.mlx_ptr->height - game->gun.frames[i]->height;
	mlx_image_to_window(game->mlx.mlx_ptr, game->gun.frames[i], x, y);
	game->gun.frames[i]->enabled = false;
}

static void	load_all_gun_frames(t_game *game)
{
	int	i;

	i = FRAME_COUNT;
	while (--i >= 0)
		init_gun_frame(game, i);
}

static void	load_idle_frame(t_game *game)
{
	mlx_texture_t	*tex;
	int				x;
	int				y;

	tex = mlx_load_png("./textures/gun/gun_14.png");
	game->gun.frames[14] = mlx_texture_to_image(game->mlx.mlx_ptr, tex);
	mlx_delete_texture(tex);
	x = (game->mlx.mlx_ptr->width / 2) - (game->gun.frames[14]->width / 2);
	y = game->mlx.mlx_ptr->height - game->gun.frames[14]->height + 40;
	mlx_image_to_window(game->mlx.mlx_ptr, game->gun.frames[14], x, y);
	game->gun.frames[IDLE_FRAME_INDEX]->enabled = true;
}

void	load_gun_frames(t_game *game)
{
	game->gun.frames = malloc(sizeof(mlx_image_t *) * FRAME_COUNT);
	if (!game->gun.frames)
	{
		perror("Error: malloc failed\n");
		exit_game();
	}
	load_all_gun_frames(game);
	load_idle_frame(game);
	game->text_info.alloc |= ALLOC_GUN;
	game->gun.frame_count = FRAME_COUNT;
	game->gun.frame_delay = 5;
}
