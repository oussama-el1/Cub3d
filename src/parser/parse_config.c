/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:08:14 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/05/18 11:27:10 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

bool	parse_config_line(char *line, t_config *config);
bool	is_config_line(const char *line);

bool	load_textures(t_game *game)
{
	game->config.n_texture_ptr = mlx_load_png(game->config.n_texture);
	game->config.s_texture_ptr = mlx_load_png(game->config.s_texture);
	game->config.e_texture_ptr = mlx_load_png(game->config.e_texture);
	game->config.w_texture_ptr = mlx_load_png(game->config.w_texture);
	if (!game->config.n_texture_ptr || !game->config.s_texture_ptr
		|| !game->config.e_texture_ptr || !game->config.w_texture_ptr)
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

bool	parse_config_line(char *line, t_config *config)
{
	char	**splitted;

	splitted = ft_split(line, ' ');
	if (!splitted || !*splitted)
		return (free_split(splitted), false);
	if (texture_identifier(splitted[0]))
	{
		if (!ft_strcmp(splitted[0], "NO") && !config->n_texture)
			return (parse_texture(splitted, &config->n_texture));
		else if (!ft_strcmp(splitted[0], "SO") && !config->s_texture)
			return (parse_texture(splitted, &config->s_texture));
		else if (!ft_strcmp(splitted[0], "EA") && !config->e_texture)
			return (parse_texture(splitted, &config->e_texture));
		else if (!ft_strcmp(splitted[0], "WE") && !config->w_texture)
			return (parse_texture(splitted, &config->w_texture));
	}
	else if (color_identifier(splitted[0]))
	{
		if (!ft_strcmp(splitted[0], "F") && config->floor_color.r == -1)
			return (parse_color(splitted, &config->floor_color));
		else if (!ft_strcmp(splitted[0], "C") && config->ceiling_color.r == -1)
			return (parse_color(splitted, &config->ceiling_color));
	}
	printf("Error\nDuplicate config identifier: %s\n", splitted[0]);
	return (free_split(splitted), false);
}
