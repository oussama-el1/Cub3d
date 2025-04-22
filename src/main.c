# include "../includes/cub3d.h"

bool	validate_file_ext(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len < 4)
		return (false);
	return (!ft_strcmp(filename + len - 4, ".cub"));
}


int	main(int ac, char **av)
{
	t_game	game;

	if (ac != 2)
	{
		printf("Error\nInvalid number of arguments\nUsage: ./cub3D ./map.cub\n");
		return (1);
	}
	if (!validate_file_ext(av[1]))
		return (printf("Error\nInvalid file extention\n"), 1);
	if (!parse_cub_file(av[1], &game))
	{
		printf("Error\nFailed to parse cub file\n");
		return (1);
	}
	return (0);
}
