
#include "get_next_line.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new;
	size_t	len;
	size_t	i;
	size_t	j;

	len = ft_strlen(s1) + ft_strlen(s2);
	new = malloc(sizeof(char) * (len + 1));
	if (!(new))
		return (0);
	i = 0;
	while (s1[i])
	{
		new[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		new[i] = s2[j];
		j++;
		i++;
	}
	new[i] = '\0';
	return (new);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}


// char *ft_strchr(char *s, int c)
// {
//     size_t  i;

//     i = 0;
//     while (s[i++])
//     {
//         if (s[i] == c)
//             return (&s[i]);
//     }
//     return (NULL);
// }

char    *ft_strdup(char *s)
{
    char    *str;
    size_t  len;
    size_t  i;

    i = 0;
    len = ft_strlen(s);
    str = malloc(len + 1);
    if (!str)
        return (NULL);
    str[len] = '\0';
    while (s[i])
    {
        str[i] = s[i];
        i++;
    }
    return (str);
}