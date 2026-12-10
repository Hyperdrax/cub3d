//42-Header

#include "cub3d.h"

void	free_split(char **split)
{
	int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	free_data(t_data *data)
{
	free_split(data->raw_data);
	free_split(data->map);
	free(data->no_tex);
	free(data->so_tex);
	free(data->ea_tex);
	free(data->we_tex);
}
