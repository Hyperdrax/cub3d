//42-Header

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;
	//int i = 0;

	if (argc != 2)
		return (err_handler(ERR_USAGE));
	if (argc == 2)
	{
		if (!check_extension(argv[1]))
			return (err_handler(ERR_FILE_EXTENSION));
		ft_bzero(&data, sizeof(t_data));
		if (parser(argv[1], &data))
		{
			return (1);
		}
		//while (data.raw_data[i])
		//{
		//	printf("%d: [%s]\n", i, data.raw_data[i]);
		//	i++;
		//}
		free_split(data.raw_data);
	}
	return (0);
}
