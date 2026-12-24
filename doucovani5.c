#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 124

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return 1;
    }
    
    char (*text)[MAX_LINE] = NULL;
    int *reapit;

    int n = atoi(argv[1]);

    if (n > 0)
    {
        text = malloc((size_t)n * MAX_LINE);
        reapit = calloc((size_t)n, sizeof(int));
        if (text == NULL || reapit == NULL)
        {
            free(text);
            free(reapit);
            return 1;
        }
    }
    
    for (int i = 0; i < n; i++)
    {
        fgets(text, MAX_LINE, stdin);
        text[strspn(text, "\r\n")] = '\0';
    }
    



    free(text);
    free(reapit);
    return 0;
}