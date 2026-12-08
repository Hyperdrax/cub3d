//42-Header

#include "cub3d.h"

t_error_code	parse_6_elements(t_data *data, int *map_starts)
{
	t_error_code	status;
	int				i;
	char			*line;
	int				count_elements;

	i = 0;
	count_elements = 0;
	while (data->raw_data[i])
	{
		line = skip_spaces(data->raw_data[i]);
		if (line[0] == '\0')
		{
			i++;
			continue ;
		}
		else if ((ft_strncmp(line, "NO", 2) == 0 && ft_isspace(line[2]))
			|| (ft_strncmp(line, "SO", 2) == 0 && ft_isspace(line[2]))
			|| (ft_strncmp(line, "WE", 2) == 0 && ft_isspace(line[2]))
			|| (ft_strncmp(line, "EA", 2) == 0 && ft_isspace(line[2])))
		{
			status = parse_texture(line, data);
			count_elements++;
		}
		else if ((ft_strncmp(line, "F", 1) == 0 && ft_isspace(line[1]))
			|| (ft_strncmp(line, "C", 1) == 0 && ft_isspace(line[1])))
		{
			status = parse_f_c_color(line, data);
			count_elements++;
		}
		else if (line[0] == '1' || line[0] == '0')
			break ;
		else
			return (ERR_UNKNOWN_IDENTIFIER);
		if (status != ERR_OK)
			return (status);
		i++;
	}
	if (count_elements != 6)
		return (ERR_MISSING_ELEMENT);
	if (data->raw_data[i] == NULL)
		return (ERR_MISSING_MAP);
	*map_starts = i;
	return (ERR_OK);
}

