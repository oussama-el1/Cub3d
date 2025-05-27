/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yslami <yslami@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:08:14 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/25 18:00:18 by yslami           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

bool	parse_config_line(char *line, t_data *data);
bool	is_config_line(const char *line);

bool	load_textures(t_game *g)
{
	g->data.texs = (t_tex *)malloc(4 * sizeof(t_tex));
	if (!g->data.texs)
		rerturn (0);
	g->data.texs[NO].tex = mlx_load_png(g->data.texs[NO].path);
	g->data.texs[SO].tex = mlx_load_png(g->data.texs[SO].path);
	g->data.texs[WE].tex = mlx_load_png(g->data.texs[WE].path);
	g->data.texs[EA].tex = mlx_load_png(g->data.texs[EA].path);
	if (!g->data.texs[NO].tex || !g->data.texs[SO].tex ||
		!g->data.texs[WE].tex || !g->data.texs[EA].tex)
	{
		printf("Error\n%s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	return (1);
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

bool	parse_config_line(char *line, t_data *data)
{
	char	**splitted;

	splitted = ft_split(line, ' ');
	if (!splitted || !*splitted)
		return (free_split(splitted), false);
	if (texture_identifier(splitted[0]))
	{
		if (!ft_strcmp(splitted[0], "NO") && !data->texs[NO].path)
			return (parse_texture(splitted, &data->texs[NO].path));
		else if (!ft_strcmp(splitted[0], "SO") && !data->texs[SO].path)
			return (parse_texture(splitted, &data->texs[SO].path));
		else if (!ft_strcmp(splitted[0], "EA") && !data->texs[EA].path)
			return (parse_texture(splitted, &data->texs[EA].path));
		else if (!ft_strcmp(splitted[0], "WE") && !data->texs[WE].path)
			return (parse_texture(splitted, &data->texs[WE].path));
	}
	else if (color_identifier(splitted[0]))
	{
		if (!ft_strcmp(splitted[0], "F") && data->floor.r == -1)
			return (parse_color(splitted, &data->floor));
		else if (!ft_strcmp(splitted[0], "C") && data->ceiling.r == -1)
			return (parse_color(splitted, &data->ceiling));
	}
	printf("Error\nDuplicate config identifier: %s\n", splitted[0]);
	return (free_split(splitted), false);
}
