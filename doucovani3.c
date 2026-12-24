#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 128

int main(int argc, char *argv[])
{
    if (argc !=2)
    {
        return 1;
    }

    int n = atoi(argv[1]);


    int *reapit = NULL;
    char (*line)[MAX_LINE] = NULL;
    char text[MAX_LINE];

    //masyv

    if (n > 0)
    {
        line = malloc((size_t)n * MAX_LINE);
        reapit = calloc((size_t)n, sizeof(int));
        if (line == NULL || reapit == NULL)
        {
            free(line);
            free(reapit);
            return 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        fgets(text, MAX_LINE, stdin);
        text[strcspn(text, "\r\n")] = '\0';
        strcpy(line[i], text);
    }

    while (fgets(text, MAX_LINE, stdin) != NULL)
    {
        strcspn(text, "\n");

        char *word = strtok(text, " ");

        for (int j = 0; j < n; j++)
        {
            while (word != NULL)
            {
                word = strtok(text, " ");
                if (strcmp(word, line[j]) == 0)
                {
                    reapit[j]++;
                    break;
                }
            }
        }   
        
    }
    
    for (int i = 0; i < n; i++)
    {
        printf("%s %d", line[i], reapit[i]);
    }
    free(line);
    free(reapit);
    return 0;
}