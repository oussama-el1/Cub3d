# include "../../includes/cub3d.h"

bool	start_map_parsing(char *line);
bool	parse_map_lines(int fd, char *first_line, t_map *map);
bool	add_map_line(t_map *map, char *line);

bool	parse_map_lines(int fd, char *first_line, t_map *map)
{
    (void)fd;
    (void)first_line;
    (void)map;
    return (true);
}