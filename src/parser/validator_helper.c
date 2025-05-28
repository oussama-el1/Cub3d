/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validator_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:21:45 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/27 18:04:47 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

static bool	creat_padding(char **temp, int len)
{
	int	i;

	*temp = malloc(len + 1);
	if (!*temp)
		return (false);
	i = 0;
	while (i < len)
	{
		(*temp)[i] = ' ';
		i++;
	}
	(*temp)[i] = '\0';
	return (true);
}

bool	pad_map_lines(t_map *map)
{
	int		i;
	int		len;
	char	*temp;
	char	*new_line;

	temp = NULL;
	i = 0;
	while (i < map->height)
	{
		len = ft_strlen(map->map[i]);
		if (len < map->width)
		{
			if (!creat_padding(&temp, map->width - len))
				return (free(temp), false);
			new_line = ft_strjoin_and_free(map->map[i], temp);
			if (!new_line)
				return (free(temp), false);
			map->map[i] = new_line;
			free(temp);
		}
		i++;
	}
	return (true);
}

void	init_game(t_game *g)
{
	g->img = NULL;
	g->mlx = NULL;
	g->map.lines = NULL;
	g->map.map = NULL;
	g->config.config_count = 0;
	g->config.n_texture_ptr = NULL;
	g->config.s_texture_ptr = NULL;
	g->config.w_texture_ptr = NULL;
	g->config.e_texture_ptr = NULL;
	g->config.n_texture = NULL;
	g->config.s_texture = NULL;
	g->config.e_texture = NULL;
	g->config.w_texture = NULL;
	g->config.floor_color = (t_color){-1, -1, -1};
	g->config.ceiling_color = (t_color){-1, -1, -1};
	g->map.height = 0;
	g->map.width = 0;
	g->map.lines = NULL;
}

void	delete_textures(t_game *game)
{
	if (game->config.n_texture_ptr)
		mlx_delete_texture(game->config.n_texture_ptr);
	if (game->config.s_texture_ptr)
		mlx_delete_texture(game->config.s_texture_ptr);
	if (game->config.e_texture_ptr)
		mlx_delete_texture(game->config.e_texture_ptr);
	if (game->config.w_texture_ptr)
		mlx_delete_texture(game->config.w_texture_ptr);
}
