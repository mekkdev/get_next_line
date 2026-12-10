/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_new_line2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: himekkao <himekkao@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:05:56 by himekkao          #+#    #+#             */
/*   Updated: 2026/12/09 23:21:20 by himekkao         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char    *read_file(int fd, char *stash)
{
    int             char_read;
    char            buf[BUFFER_SIZE + 1];

    char_read = 1;
    while(!(check_newline(stash)) && char_read > 0)
    {
        char_read = read(fd, buf, BUFFER_SIZE);
        if (char_read < 0)
          return (NULL);
        if (char_read == 0)
            break;
        buf[char_read] = '\0';
        stash = ft_strjoin(stash, buf);
        if (!stash)
            return (NULL); 
    }
    return (stash);
}

static char    *update_stash(char *stash)
{

}

static char    *extract_line(char *stash)
{
    char    *line;
    int     i;
    int     j;

    i = 0;
    if (stash[i] == '\0')
        return NULL;
    while (stash[i] && stash[i] != '\n')
        i++;
    if (stash[i] == '\n')
        i++;
    line = malloc(i + 1);
    if (!line)
        return (NULL);
    line[i] = '\0';
    j = 0;
    while (stash[--i])
        line[i] = stash[i];
    return (line);
}


static int check_newline(char *stash)
{
    size_t  i;

    if (!stash)
        return (NULL);
    i = 0;
    while(stash[i])
    {
        if (stash[i] == '\n')
            return (1);
        i++;
    }
    return (0);
}


char *get_next_line(int fd)
{
    static char     *stash = NULL;
    char            *line;

    if (fd < 0  || BUFFER_SIZE < 1)
        return (NULL);
    stash = read_file(fd, stash);
    if (!stash)
        return (NULL);
    line = extrat_line(stash);
    stash = update_stash(stash);
    return (line);
}






int main()
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    line = get_next_line(fd);
    printf("line 1 : %s", line);
    free(line);
    

    line = get_next_line(fd);
    printf("line 2 : %s", line);
    free(line);

    line = get_next_line(fd);
    printf("line 3 : %s", line);
    free(line);

    // line = get_next_line(fd);
    // printf("line 4 : %s", line);

    // line = get_next_line(fd);
    // printf("line 5 : %s", line);
}