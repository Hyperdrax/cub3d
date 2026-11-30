#include "cub3d.h"
#include <unistd.h>

int	cub_strlen(const char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*cub_strdup(const char *s)
{
	char	*dup;
	int		i;

	dup = malloc(cub_strlen(s) + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (s[i])
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

int	cub_error(const char *msg)
{
	write(2, "Error\n", 6);
	write(2, msg, cub_strlen(msg));
	write(2, "\n", 1);
	return (1);
}
