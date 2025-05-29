/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:08:14 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/29 16:28:15 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	load_textures(t_game *g)
{
	g->texs[NO].tex = mlx_load_png(g->texs[NO].path);
	if (!g->texs[NO].tex)
		(printf("Error\n%s\n", mlx_strerror(mlx_errno)), exit_game());
	g->texs[SO].tex = mlx_load_png(g->texs[SO].path);
	if (!g->texs[SO].tex)
		(free_loaded_textures(g, 1), printf("Error\n%s\n", \
			mlx_strerror(mlx_errno)), exit_game());
	g->texs[WE].tex = mlx_load_png(g->texs[WE].path);
	if (!g->texs[WE].tex)
		(free_loaded_textures(g, 2), printf("Error\n%s\n", \
			mlx_strerror(mlx_errno)), exit_game());
	g->texs[EA].tex = mlx_load_png(g->texs[EA].path);
	if (!g->texs[EA].tex)
		(free_loaded_textures(g, 3), printf("Error\n%s\n", \
			mlx_strerror(mlx_errno)), exit_game());
	g->text_info.alloc |= ALLOC_TEXTURES;
}

static bool	texture_identifier(char *id)
{
	return (!ft_strcmp(id, "NO") || !ft_strcmp(id, "SO")
		|| !ft_strcmp(id, "WE") || !ft_strcmp(id, "EA"));
}

static bool	color_identifier(char *id)
{
	return (!ft_strcmp(id, "F") || !ft_strcmp(id, "C"));
}

bool	is_config_line(const char *line)
{
	char	**splitted;

	splitted = ft_split(line, ' ');
	if (!splitted)
		return (false);
	if (!*splitted)
		return (free_split(splitted), false);
	if ((texture_identifier(splitted[0])
			|| color_identifier(splitted[0]))
		&& (splitted[1] && ft_strlen(splitted[1]) > 0))
	{
		free_split(splitted);
		return (true);
	}
	free_split(splitted);
	return (false);
}

bool	parse_config_line(char *line, t_game *data)
{
	char	**splitted;

	splitted = ft_split(line, ' ');
	if (!splitted || !*splitted)
		return (free_split(splitted), false);
	if (texture_identifier(splitted[0]))
		return (give_path(splitted, data));
	else if (color_identifier(splitted[0]))
	{
		if (!ft_strcmp(splitted[0], "F") && !is_color_set(data->floor))
			return (parse_color(splitted, &data->floor));
		else if (!ft_strcmp(splitted[0], "C") && !is_color_set(data->ceiling))
			return (parse_color(splitted, &data->ceiling));
	}
	printf("Error\nDuplicate config identifier: %s\n", splitted[0]);
	return (free_split(splitted), false);
}
