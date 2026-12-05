
#include "get_next_line.h"

#include <stdio.h>

char    *update_stash(char  *stash)
{
    size_t  i;
    size_t  j;
    char    *new_stash;
    size_t  len_new_stash;

    i = 0;
    while (stash[i] && stash[i] != '\n')
        i++;
    if (stash[i + 1])
        len_new_stash = ft_strlen(&stash[i + 1]);
    else
        len_new_stash = 0;
    new_stash = malloc(len_new_stash + 1);
    if (!new_stash)
        return (NULL);
    new_stash[len_new_stash] = '\0';
    j = 0;
    while (stash[i + 1])
    {
        new_stash[j] = stash[i + 1];
        i++;
        j++;
    }
    free(stash);
    return (new_stash);
}

char    *extract_line(char  *stash)
{
    int  i;
    char    *line;

    i = 0;
    while (stash[i] && stash[i] != '\n')
        i++;
    line = malloc(i + 1 + 1);
    if (!line)
        return (NULL);
    line[i + 1] = '\0';
    while (i >= 0)
    {
        line[i] = stash[i];
        i--;
    }
    return (line);
}

int check_newline(char *stash)
{
    size_t  i;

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
    int             char_read;
    char            buf[BUFFER_SIZE + 1];
    static char     *stash = "";
    char            *line;
    int             i;
    static int      counter = 0;

    while ((char_read = read(fd, buf, BUFFER_SIZE)) > 0)
    {
        buf[char_read] = '\0';
        stash = ft_strjoin(stash, buf);
        // printf("stash after strjoin: %s \n", stash);
        if (!stash)
            return (NULL);
        if (check_newline(stash))
        {
            line = extract_line(stash);
            if (!line)
                return (NULL);
            stash = update_stash(stash);
            if (!stash)
                return (NULL);
            return (line);
        }
    }
    i = 0;
    if (counter == 0 && stash[i])
    {
        counter++;
        return (stash);
    }
    else
        return (NULL);
}

int main()
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    line = get_next_line(fd);
    printf("line 1 : %s", line);

    line = get_next_line(fd);
    printf("line 2 : %s", line);

    line = get_next_line(fd);
    printf("line 3 : %s", line);

    line = get_next_line(fd);
    printf("line 4 : %s", line);

    line = get_next_line(fd);
    printf("line 4 : %s", line);
}