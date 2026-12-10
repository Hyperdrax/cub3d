//42-Header

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
		return (err_handler(ERR_USAGE));
	if (argc == 2)
	{
		if (!check_extension(argv[1]))
			return (err_handler(ERR_FILE_EXTENSION));
		ft_bzero(&data, sizeof(t_data));
		if (parser(argv[1], &data))
		{
			free_data(&data);
			return (1);
		}
		free_data(&data);
	}
	return (0);
}
