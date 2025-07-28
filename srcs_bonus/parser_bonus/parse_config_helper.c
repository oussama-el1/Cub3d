/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config_helper.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oel-hadr <oel-hadr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 17:05:39 by oel-hadr          #+#    #+#             */
/*   Updated: 2025/07/28 11:05:18 by oel-hadr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus_cub3d.h"

bool	give_path(char **arr, char *line, t_game *game)
{
	char	*path;
	int		dir;

	path = ft_strchr(line, ' ');
	if (!path || !*path || !*(path + 1))
	{
		free_split(arr);
		printf("Error\nInvalid texture format\n");
		return (false);
	}
	dir = get_dir(arr[0]);
	game->texs[dir].path = ft_strtrim(path + 1, " ");
	if (!game->texs[get_dir(arr[0])].path)
	{
		free_split(arr);
		printf("Error\nFailed to allocate memory for texture path\n");
		return (false);
	}
	free_split(arr);
	return (true);
}

static char	*join_tokens(char **tokens)
{
	char	*joined;

	joined = ft_strdup("");
	if (!joined)
		return (NULL);
	while (*tokens)
	{
		joined = ft_strjoin_and_free(joined, *tokens);
		if (!joined)
			return (NULL);
		tokens++;
	}
	return (joined);
}

static bool	validate_rgb_values(char **rgb, t_color *color)
{
	int	r;
	int	g;
	int	b;

	if (ft_size(rgb) != 3)
	{
		printf("Error\nInvalid RGB format\n");
		return (false);
	}
	if (!is_valid_number(rgb[0]) || !is_valid_number(rgb[1])
		|| !is_valid_number(rgb[2]))
		return (printf("Error\nInvalid RGB format\n"), false);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		printf("Error\nRGB values must be between 0 and 255\n");
		return (false);
	}
	color->r = (uint8_t)r;
	color->g = (uint8_t)g;
	color->b = (uint8_t)b;
	color->a = 255;
	return (true);
}

static bool	valid_rgb_format(char *rgb_str)
{
	int	i;

	if (rgb_str[0] == '\0')
		return (false);
	i = 0;
	while (rgb_str[i])
	{
		if (rgb_str[i] == ',')
		{
			if (i == 0 || rgb_str[i + 1] == '\0')
				return (false);
			if (rgb_str[i + 1] == ',')
				return (false);
		}
		i++;
	}
	return (true);
}

bool	parse_color(char **splitted, t_color *color)
{
	char	*rgb_str;
	char	**rgb;
	bool	status;

	if (ft_size(splitted) < 2)
		return (printf("Error\nInvalid RGB format\n"), false);
	if (ft_size(splitted) > 2)
		rgb_str = join_tokens(&splitted[1]);
	else
		rgb_str = ft_strdup(splitted[1]);
	if (!rgb_str)
		return (free_split(splitted), false);
	if (!valid_rgb_format(rgb_str))
	{
		printf("Error\nInvalid RGB format\n");
		return (free(rgb_str), free_split(splitted), false);
	}
	rgb = ft_split(rgb_str, ',');
	free(rgb_str);
	if (!rgb)
		return (false);
	status = validate_rgb_values(rgb, color);
	free_split(rgb);
	free_split(splitted);
	return (status);
}
