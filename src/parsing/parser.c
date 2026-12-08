//42-Header
#include "cub3d.h"

/**
 * Removes the newline character from the end of the line if it exist
 */
static void	remove_newline(char *line)
{
	int	len;

	if (!line)
		return ;
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
}

static t_error_code	read_lines_to_list(int fd, t_list **list)
{
	char	*line;
	t_list	*new_node;

	while ((line = get_next_line(fd)) != NULL)
	{
		remove_newline(line);
		new_node = ft_lstnew(line);
		if (!new_node)
		{
			free(line);
			ft_lstclear(list, free);
			return (ERR_ALLOC);
		}
		ft_lstadd_back(list, new_node);
	}
	if (*list == NULL)
		return (ERR_EMPTY_FILE);
	return (ERR_OK);
}

static char	**list_to_arr(t_list *list)
{
	int		size;
	int		i;
	char	**arr;
	t_list	*current;

	size = ft_lstsize(list);
	arr = malloc(sizeof(char *) * (size + 1));
	if (!arr)
		return (NULL);
	i = 0;
	while (list)
	{
		arr[i] = list->content;
		current = list;
		list = list->next;
		free(current);
		i++;
	}
	arr[i] = NULL;
	return (arr);
}

/**
 * Open the file with the given name and store the file descriptor in the provided ptr.
 * @param cub_name The name of the file to open
 * @param fd A pointer to an integer where the fd will be stored
 * @return ERR_OK if the file was opened successfully, ERR_FILE_OPEN otherwise
 */
static t_error_code	open_file(int *fd, char *cub_name)
{
	*fd = open(cub_name, O_RDONLY);
	if (*fd == -1)
		return (ERR_FILE_OPEN);
	return (ERR_OK);
}

t_error_code	parser(char *cub_name, t_data *data)
{
	int				fd;
	t_list			*list;
	t_error_code	status;
	int				map_start;

	if (open_file(&fd, cub_name) != ERR_OK)
		return (err_handler(ERR_FILE_OPEN));
	list = NULL;
	status = read_lines_to_list(fd, &list);
	close(fd);
	if (status != ERR_OK)
		return (err_handler(status));
	data->raw_data = list_to_arr(list);
	if (!data->raw_data)
	{
		ft_lstclear(&list, free);
		return (err_handler(ERR_ALLOC));
	}
	status = parse_6_elements(data, &map_start);
	if (status != ERR_OK)
		return (err_handler(status));
	status = parse_map(data, map_start);
	if (status != ERR_OK)
		return (err_handler(status));
	return (0);
}
