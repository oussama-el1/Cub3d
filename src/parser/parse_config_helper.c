#include "../../includes/cub3d.h"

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
