# include "../../includes/cub3d.h"

char	*skip_spaces(char *line)
{
	while (*line == ' ')
		line++;
	return (line);
}

bool	is_empty_line(const char *line)
{
	return (line && (line[0] == '\n' || line[0] == '\0'));
}

void	free_split(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

int ft_size(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
		i++;
	return (i);
}

void	remove_newline(char **line)
{
	char	*temp;

	temp = *line;
	if (temp && temp[ft_strlen(temp) - 1] == '\n')
	{
		temp[ft_strlen(temp) - 1] = '\0';
	}
	*line = temp;
}
