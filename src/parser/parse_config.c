#include "../../includes/cub3d.h"

bool	parse_config_line(char *line, t_config *config);
bool	parse_texture(char **splitted, char **texture_path);
bool	parse_color(char **splitted, t_color *color);
bool	is_config_line(const char *line);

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
			return parse_texture(splitted, &config->n_texture);
		else if (!ft_strcmp(splitted[0], "SO") && !config->s_texture)
			return parse_texture(splitted, &config->s_texture);
		else if (!ft_strcmp(splitted[0], "EA") && !config->e_texture)
			return parse_texture(splitted, &config->e_texture);
		else if (!ft_strcmp(splitted[0], "WE") && !config->w_texture)
			return parse_texture(splitted, &config->w_texture);
	}
	else if (color_identifier(splitted[0]))
	{
		if (!ft_strcmp(splitted[0], "F") && config->floor_color.r == -1)
			return parse_color(splitted, &config->floor_color);
		else if (!ft_strcmp(splitted[0], "C") && config->ceiling_color.r == -1)
			return parse_color(splitted, &config->ceiling_color);
	}
	free_split(splitted);
	return (false);
}

bool	parse_texture(char **splitted, char **texture_path)
{
	if (!splitted[1] || splitted[2])
		return (false);
	*texture_path = ft_strdup(splitted[1]);
	if (!*texture_path)
		return (false);
	return (true);
}

bool	parse_color(char **splitted, t_color *color)
{
	char	**rgb;
	int		r;
	int		g;
	int		b;

	if (!splitted[1] || splitted[2])
		return (false);
	rgb = ft_split(splitted[1], ',');
	if (!rgb)
		return (false);
	if (!rgb[0] || !rgb[1] || !rgb[2] || rgb[3])
		return (free_split(rgb), false);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (r < 0 || r > 255 || g < 0
			|| g > 255 || b < 0 || b > 255)
		return (free_split(rgb), false);
	color->r = r;
	color->g = g;
	color->b = b;
	free_split(rgb);
	return (true);
}
