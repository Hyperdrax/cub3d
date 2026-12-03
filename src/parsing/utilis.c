//42-Header

#include "cub3d.h"

int	ft_isspace(int c)
{
	if (c == ' '
		|| c == '\t'
		|| c == '\n'
		|| c == '\v'
		|| c == '\f'
		|| c == '\r')
		return (1);
	return (0);
}

/**
 * skips leading whitespaces in a string and returns a ptr to
 * the first non-whitespace char after leading spaces.
 */
char	*skip_spaces(char *ptr)
{
	while (*ptr && ft_isspace(*ptr))
		ptr++;
	return (ptr);
}
