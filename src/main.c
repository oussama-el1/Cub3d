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
		return (1);
	printf("---------- parsing result ----------\n");
	printf("North texture: %s\n", game.config.n_texture);
	printf("South texture: %s\n", game.config.s_texture);
	printf("East texture: %s\n", game.config.e_texture);
	printf("West texture: %s\n", game.config.w_texture);
	printf("Floor color: %d, %d, %d\n", game.config.floor_color.r,
		game.config.floor_color.g, game.config.floor_color.b);
	printf("Ceiling color: %d, %d, %d\n", game.config.ceiling_color.r,
		game.config.ceiling_color.g, game.config.ceiling_color.b);
	printf("Map height: %d\n", game.map.height);
	printf("Map width: %d\n", game.map.width);
	for (int i = 0; i < game.map.height; i++)
	{
		printf("Map line %d: %s|\n", i + 1, game.map.lines[i]);
		free(game.map.lines[i]);
	}
	printf("---------- end of parsing result ----------\n");
	return (0);
}
