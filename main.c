
#include <stdio.h>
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
}
