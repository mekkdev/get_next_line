#include <stdio.h>
#include "get_next_line.h"

// char    *update_stash(char  *stash)
// {
//     size_t  i;
//     size_t  j;
//     char    *new_stash;
//     size_t  len_new_stash;
//     //size_t     index;

//     i = 0;
//     while (stash[i] && stash[i] != '\n')
//     {
//         i++;
//     }
//     if (stash[i + 1])
//         len_new_stash = ft_strlen(&stash[i + 1]);
//     else
//         len_new_stash = 0;
//     new_stash = malloc(len_new_stash + 1);
//     if (!new_stash)
//     {
//         return (NULL);
//     }
//     new_stash[len_new_stash] = '\0';
//     j = 0;
//     while (stash[i + 1])
//     {
//         new_stash[j] = stash[i + 1];
//         i++;
//         j++;
//     }
//     free(stash);
//     return (new_stash);
// }

// char    *extract_line(char  *stash)
// {
//     int  i;
//     char    *line;

//     i = 0;
//     while (stash[i] && stash[i] != '\n')
//         i++;
//     line = malloc(i + 1 + 1);
//     if (!line)
//         return (NULL);
//     line[i + 1] = '\0';
//     while (i >= 0)
//     {
//         line[i] = stash[i];
//         i--;
//     }
//     return (line);
// }

int main()
{
    char    *stash;
    char    *line;

    //stash = "\n";
    stash = ft_strdup("12\n33");
    // if (!stash)
    // {
    //     printf("null;");
    //     return (1);
    // }
    // stash = update_stash(stash);
    // if (!stash)
    // {
    //     printf("null;");
    //     return (1);
    // }
    line = extract_line(stash);
    printf("%s", line);
    free(line);

}