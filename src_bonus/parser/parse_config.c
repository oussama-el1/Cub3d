/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: root <root@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:08:14 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/06/10 19:32:45 by root             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

static void free_loaded_doors(t_game *g, const char *msg, int doors_count)
{
	(free_loaded_textures(g, 4, doors_count), printf("Error\n%s\n", \
		msg), exit_game());
}

static void	load_doors_assets(t_game *g)
{
	char	*file_name;
	int		idx;

	g->doors.doors_count = 9;
	g->doors.assets = malloc(sizeof(mlx_texture_t *) * g->doors.doors_count);
	if (!g->doors.assets)
		free_loaded_doors(g, "malloc Fail", 0);
	idx = -1;
	while (++idx < g->doors.doors_count)
	{
		file_name = ft_itoa(idx + 1);
		if (!file_name)
			free_loaded_doors(g, "malloc Fail", idx);
		file_name = ft_strjoin_and_free(file_name, ".png");
		if (!file_name)
			free_loaded_doors(g, "malloc Fail", idx);
		file_name = ft_strjoin("./textures/doors/", file_name);
		if (!file_name)
			free_loaded_doors(g, "malloc Fail", idx);
		g->doors.assets[idx] = mlx_load_png(file_name);
		if (!g->doors.assets[idx])
			free_loaded_doors(g, mlx_strerror(mlx_errno), idx);
		free(file_name);
		file_name = NULL;
	}
}

void	load_textures(t_game *g)
{
	g->door_key_down = 0;
	g->texs[NO].tex = mlx_load_png(g->texs[NO].path);
	if (!g->texs[NO].tex)
		(printf("Error\n%s\n", mlx_strerror(mlx_errno)), exit_game());
	g->texs[SO].tex = mlx_load_png(g->texs[SO].path);
	if (!g->texs[SO].tex)
		(free_loaded_textures(g, 1, 0), printf("Error\n%s\n", \
			mlx_strerror(mlx_errno)), exit_game());
	g->texs[WE].tex = mlx_load_png(g->texs[WE].path);
	if (!g->texs[WE].tex)
		(free_loaded_textures(g, 2, 0), printf("Error\n%s\n", \
			mlx_strerror(mlx_errno)), exit_game());
	g->texs[EA].tex = mlx_load_png(g->texs[EA].path);
	if (!g->texs[EA].tex)
		(free_loaded_textures(g, 3, 0), printf("Error\n%s\n", \
			mlx_strerror(mlx_errno)), exit_game());
	if (g->text_info.door)
		load_doors_assets(g);
	else
		g->doors = (t_door){NULL, 0, CLOSED, 0, 0, 0};
	g->text_info.alloc |= ALLOC_TEXTURES;
}

static bool	texture_identifier(char *id)
{
	return (!ft_strcmp(id, "NO") || !ft_strcmp(id, "SO")
		|| !ft_strcmp(id, "WE") || !ft_strcmp(id, "EA"));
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
			|| (!ft_strcmp(splitted[0], "F")
			|| !ft_strcmp(splitted[0], "C")))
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
		return (give_path(splitted, line, data));
	else if (!ft_strcmp(splitted[0], "F") || !ft_strcmp(splitted[0], "C"))
	{
		if (!ft_strcmp(splitted[0], "F") && !is_color_set(data->floor))
			return (parse_color(splitted, &data->floor));
		else if (!ft_strcmp(splitted[0], "C") && !is_color_set(data->ceiling))
			return (parse_color(splitted, &data->ceiling));
	}
	printf("Error\nDuplicate config identifier: %s\n", splitted[0]);
	return (free_split(splitted), false);

}