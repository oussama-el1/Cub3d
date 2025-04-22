#include "../../includes/cub3d.h"

bool	parse_texture(char **splitted, char **texture_path)
{
	if (ft_size(splitted) != 2)
	{
		free_split(splitted);
		return (false);
	}
	*texture_path = ft_strdup(splitted[1]);
	if (!*texture_path)
		return (false);
	return (true);
}

bool is_valid_number(char *str)
{
	int i;

	i = 0;
	if (str[i] == '+')
		i++;
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (false);
		i++;
	}
	return (true);
}

static char	*join_color_tokens(char **tokens)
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
		return (false);
	if (!is_valid_number(rgb[0]) || !is_valid_number(rgb[1]) || !is_valid_number(rgb[2]))
		return (false);
	r = ft_atoi(rgb[0]);
	g = ft_atoi(rgb[1]);
	b = ft_atoi(rgb[2]);
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
		return (false);
	color->r = r;
	color->g = g;
	color->b = b;
	return (true);
}

bool	parse_color(char **splitted, t_color *color)
{
	char	*rgb_str;
	char	**rgb;
	bool	status;

	if (ft_size(splitted) < 2)
		return (false);
	if (ft_size(splitted) > 2)
		rgb_str = join_color_tokens(&splitted[2]);
	else
		rgb_str = ft_strdup(splitted[1]);
	if (!rgb_str)
		return (false);
	rgb = ft_split(rgb_str, ',');
	free(rgb_str);
	if (!rgb)
		return (false);
	status = validate_rgb_values(rgb, color);
	free_split(rgb);
	free_split(splitted);
	return (status);
}
