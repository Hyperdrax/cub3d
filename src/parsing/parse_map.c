//42-Header

#include "cub3d.h"


/**
 * @brief Checks if the map is interrupted by empty lines.
 */
static t_error_code	check_map_line(char **raw_data,
	int map_starts, int *map_end)
{
	int	i;

	i = map_starts;
	while (raw_data[i])
		i++;
	i--;
	while (i >= map_starts && raw_data[i][0] == '\0')
		i--;
	*map_end = i;
	i = map_starts;
	while (i <= *map_end)
	{
		if (raw_data[i][0] == '\0')
			return (ERR_MAP_INTERRUPTED);
		i++;
	}
	return (ERR_OK);
}

/**
 * @brief Measures the height and width of the map.
 */
static void	measure_map(t_data *data, int map_start, int map_end)
{
	int	top_len;
	int	len;
	int	i;

	top_len = 0;
	len = 0;
	i = map_start;
	while (i <= map_end)
	{
		len = ft_strlen(data->raw_data[i]);
		if (len > top_len)
			top_len = len;
		i++;
	}
	data->height = map_end - map_start + 1;
	data->width = top_len;
}

/**
 * @brief Builds (allocate memory) the map from the raw_data.
 * And fills the map with spaces for empty cells,
 * so the map is rectangular.
 */
static t_error_code	build_map(t_data *data, int map_start)
{
	int		y;
	char	*row;

	data->map = malloc(sizeof(char *) * (data->height + 1));
	if (!data->map)
		return (ERR_ALLOC);
	y = 0;
	while (y < data->height)
	{
		row = malloc(sizeof(char) * (data->width + 1));
		if (!row)
		{
			data->map[y] = NULL; // Mark the end of the map to avoid freeing uninitialized memory (for free_data())
			return (ERR_ALLOC);
		}
		ft_memset(row, ' ', data->width);
		ft_memcpy(row, data->raw_data[map_start + y],
			ft_strlen(data->raw_data[map_start + y]));
		row[data->width] = '\0';
		data->map[y] = row;
		y++;
	}
	data->map[y] = NULL;
	return (ERR_OK);
}

static int	check_char(char c)
{
	if (c == 'N'
		|| c == 'S'
		|| c == 'E'
		|| c == 'W')
		return (1);
	return (0);
}

static t_error_code	valid_char_and_player(t_data *data)
{
	int		y;
	int		x;
	char	c;
	int		player_count;

	y = 0;
	x = 0;
	player_count = 0;
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			c = data->map[y][x];
			if (check_char(c))
			{
				player_count++;
				data->player.x = x;
				data->player.y = y;
				data->player.direction = c;
			}
			else if (c != '0' && c != '1' && c != ' ')
				return (ERR_INVALID_MAP_CHAR);
			x++;
		}
		y++;
	}
	if (player_count != 1)
		return (ERR_PLAYER_COUNT);
	return (ERR_OK);
}

static int	check_surrounding_cells(t_data *data, int x, int y)
{
	if (data->map[y - 1][x] == ' '
		|| data->map[y + 1][x] == ' '
		|| data->map[y][x - 1] == ' '
		|| data->map[y][x + 1] == ' ')
		return (1);
	return (0);
}

/**
 * @brief Validates the map to ensure it is closed.
 * By checking first : all '0' and player positions are not on the edges of the map.
 * Then
 */
static t_error_code	valid_map(t_data *data)
{
	int	y;
	int	x;

	y = 0;
	x = 0;
	while (y < data->height)
	{
		x = 0;
		while (x < data->width)
		{
			if (data->map[y][x] != '0' && !check_char(data->map[y][x]))
			{
				x++;
				continue ;
			}
			if (y == 0 || y == data->height - 1
				|| x == 0 || x == data->width - 1)
				return (ERR_MAP_NOT_CLOSED);
			if (check_surrounding_cells(data, x, y))
				return (ERR_MAP_NOT_CLOSED);
			x++;
		}
		y++;
	}
	return (ERR_OK);
}

t_error_code	parse_map(t_data *data, int map_starts)
{
	t_error_code	status;
	int				map_end;

	status = check_map_line(data->raw_data, map_starts, &map_end);
	if (status != ERR_OK)
		return (status);
	measure_map(data, map_starts, map_end);
	status = build_map(data, map_starts);
	if (status != ERR_OK)
		return (status);
	status = valid_char_and_player(data);
	if (status != ERR_OK)
		return (status);
	status = valid_map(data);
	if (status != ERR_OK)
		return (status);
	return (ERR_OK);
}
