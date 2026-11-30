#include "cub3d.h"

/*
** Temporary hardcoded map. Later the .cub parser fills t_map instead,
** and nothing else in the program has to change.
** Rows are copied into malloc'd strings so ownership is the same as
** it will be with the parser (map_free works for both).
*/
static const char	*static_row(int i)
{
	static const char	*rows[] = {
		"1111111111111111",
		"1000000000000001",
		"1001100000011001",
		"1001000000001001",
		"1000000110000001",
		"1000000110000001",
		"1000000000000001",
		"1001000N00001001",
		"1001100000011001",
		"1000000000000001",
		"1111111111111111",
		NULL
	};

	return (rows[i]);
}

int	map_load_static(t_map *map)
{
	int	i;

	map->height = 0;
	while (static_row(map->height))
		map->height++;
	map->grid = malloc(sizeof(char *) * (map->height + 1));
	if (!map->grid)
		return (1);
	map->width = 0;
	i = 0;
	while (i < map->height)
	{
		map->grid[i] = cub_strdup(static_row(i));
		if (!map->grid[i])
		{
			map_free(map);
			return (1);
		}
		if (cub_strlen(map->grid[i]) > map->width)
			map->width = cub_strlen(map->grid[i]);
		i++;
	}
	map->grid[i] = NULL;
	return (0);
}

void	map_free(t_map *map)
{
	int	i;

	if (!map->grid)
		return ;
	i = 0;
	while (map->grid[i])
		free(map->grid[i++]);
	free(map->grid);
	map->grid = NULL;
}

/*
** Anything outside the map, or a space (void), counts as wall.
** This guarantees the DDA loop always stops, even on a broken map.
*/
int	map_is_wall(t_map *map, int x, int y)
{
	if (y < 0 || y >= map->height || x < 0)
		return (1);
	if (x >= cub_strlen(map->grid[y]))
		return (1);
	return (map->grid[y][x] == '1' || map->grid[y][x] == ' ');
}
