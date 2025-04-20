# include "../../includes/cub3d.h"

bool	parse_config_line(char *line, t_config *config);
bool	parse_texture(char *line, char **texture_path);
bool	parse_color(char *line, t_color *color);
bool	is_config_line(const char *line);

static bool	valid_identifier(char *id)
{
	return (!ft_strcmp(id, "NO") || !ft_strcmp(id, "SO")
			|| !ft_strcmp(id, "WE") || !ft_strcmp(id, "EA")
			|| !ft_strcmp(id, "F") || !ft_strcmp(id, "C"));
}

bool	is_config_line(const char *line)
{
	char	**splitted;

	splitted = ft_split(line, ' ');
	if (!splitted)
		return (false);
	if (!*splitted)
		return (free_split(splitted), false);
	if (valid_identifier(splitted[0])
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

}

