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

#include <stdio.h>

static int check_newline(char *stash)
{
    size_t  i;

    if (!stash)
        return (0);
    i = 0;
    while(stash[i])
    {
        if (stash[i] == '\n')
            return (1);
        i++;
    }
    return (0);
}


static char    *read_file(int fd, char *stash)
{
    int             char_read;
    char            buf[BUFFER_SIZE + 1];
    char            *temp;

    char_read = 1;
    while(!(check_newline(stash)) && char_read > 0)
    {
        char_read = read(fd, buf, BUFFER_SIZE);
        if (char_read < 0)
        {
            free(stash);
            return (NULL);
        }
        if (char_read == 0)
            break;
        buf[char_read] = '\0';
        temp = ft_strjoin(stash, buf);
        if (!temp)
        {
            free(stash);
            return (NULL); 
        }
        free(stash);
        stash = temp;
    }
    return (stash);
}

static char    *update_stash(char *stash)
{
    int     i;
    int     j;
    char    *new_stash;
    int     len_new_stash;

    i = 0;
    while (stash[i] && stash[i] != '\n')
        i++;
    if (stash[i] == '\n')
        i++;
    len_new_stash = ft_strlen(&stash[i]);
    if (len_new_stash == 0)
    {
        free(stash);
        return (NULL);
    }
    new_stash = malloc(len_new_stash + 1);
    if (!new_stash)
    {
        free(stash);
        return (NULL);
    }
    new_stash[len_new_stash] = '\0';
    j = 0;
    while (stash[i])
    {
        new_stash[j] = stash[i];
        i++;
        j++;
    }
    free(stash);
    return (new_stash);
}

static char    *extract_line(char *stash)
{
    char    *line;
    int     i;

    i = 0;
    if (stash[i] == '\0')
        return (NULL);
    while (stash[i] && stash[i] != '\n')
        i++;
    if (stash[i] == '\n')
        i++;
    line = malloc(i + 1);
    if (!line)
        return (NULL);
    line[i] = '\0';
    while (i > 0 && stash[i - 1])
    {
        i--;
        line[i] = stash[i];
    }
    return (line);
}


char *get_next_line(int fd)
{
    static char     *stash = NULL;
    char            *line;

    if (fd < 0  || BUFFER_SIZE < 1)
        return (NULL);
    stash = read_file(fd, stash);
    if (!stash)
    {
        stash = (NULL);
        return (NULL);
    }
    line = extract_line(stash);
    if (!line)
    {
        free(stash);
        stash = NULL;
        return (NULL);
    }
    stash = update_stash(stash);
    return (line);
}


int main()
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    line = get_next_line(fd);
    if (!line)
    {
        close(fd);
        return (0);
    }
    printf("line 1 : %s", line);
    free(line);
    

    line = get_next_line(fd);
    if (!line)
    {
        close(fd);
        return (0);
    }
    printf("line 2 : %s", line);
    free(line);

    line = get_next_line(fd);
    if (!line)
    {
        close(fd);
        return (0);
    }
    printf("line 3 : %s", line);
    free(line);





    // line = get_next_line(fd);
    // printf("line 4 : %s", line);

    // line = get_next_line(fd);
    // printf("line 5 : %s", line);
}