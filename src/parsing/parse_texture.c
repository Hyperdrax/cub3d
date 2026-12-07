//42-Header

#include "cub3d.h"

static char	**get_texture_target(char *line, t_data *data)
{
	if (ft_strncmp(line, "NO", 2) == 0 && ft_isspace(line[2]))
		return (&data->no_tex);
	else if (ft_strncmp(line, "SO", 2) == 0 && ft_isspace(line[2]))
		return (&data->so_tex);
	else if (ft_strncmp(line, "WE", 2) == 0 && ft_isspace(line[2]))
		return (&data->we_tex);
	else if (ft_strncmp(line, "EA", 2) == 0 && ft_isspace(line[2]))
		return (&data->ea_tex);
	return (NULL);
}

static char	*skip_trailing_spaces(char *str)
{
	int	len;

	len = ft_strlen(str);
	while (ft_isspace(str[len - 1]) && len > 0)
		len--;
	str[len] = '\0';
	return (str);
}

t_error_code	parse_texture(char *line, t_data *data)
{
	char	**target;
	char	*path;

	target = get_texture_target(line, data);
	if (target == NULL)
		return (ERR_UNKNOWN_IDENTIFIER);
	if (*target != NULL)
		return (ERR_DUPLICATE_ELEMENT);
	path = skip_spaces(line + 2);
	path = skip_trailing_spaces(path);
	if (path[0] == '\0')
		return (ERR_TEXTURE_PATH);
	*target = ft_strdup(path);
	if (!*target)
		return (ERR_ALLOC);
	return (ERR_OK);
}
