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
    int n = atoi(argv[1]);
    
    char (*word)[MAX_LINE] = NULL;
    char text[MAX_LINE];
    int *reapit = NULL;
    int *score = NULL;

    int in_letter = 0;
    int letter_num = 0;

    if (n > 0)
    {
        
        reapit = calloc((size_t)n, sizeof(int));
        score = calloc((size_t)n, sizeof(int));
        if (word == NULL || reapit == NULL || score == NULL)
        {
            free(word);
            free(score);
            free(reapit);
            return 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        fgets(text, MAX_LINE, stdin);
        text[strcspn(text, "\r\n")] = '\0';
        char *comma = strchr(text, ','); 
        *comma = '\0';
        strcpy(word[i], text);
        score[i] = atoi(comma + 1);
    }
    
    while (fgets(text, MAX_LINE, stdin) != NULL)
    {
        text[strcspn(text, "\r\n")] = '\0';
        if (strcmp(text, "---") == 0)
        {
            if (in_letter == 0)
            {
                in_letter = 1;
                letter_num++;
                for (int i = 0; i < n; i++)
                {
                    reapit[i] = 0;
                }
            }
            else 
            {
                if (letter_num > 1) 
                {
                    printf("\n"); 
                }
                printf("Letter #%d\n", letter_num);
                int total = 0;
                for (int i = 0; i < n; i++)
                {
                    if (reapit[i] == 1)
                    {
                        int s = reapit[i] * score[i];
                        total += s;
                        printf("Token '%s': %d occurrence, AI score: %d\n",word[i], reapit[i], s );
                    }
                    else if (reapit[i] > 1)
                    {
                        int s = reapit[i] * score[i];
                        total += s;
                        printf("Token '%s': %d occurrences, AI score: %d\n",word[i], reapit[i], s );
                    }
                }
                printf("Total AI score: %d\n", total);
                in_letter = 0;
            }
        }
        else if (in_letter)
        {
            char *tok = strtok(text, " .,!?");
            while (tok != NULL)
            {
                for (int j = 0; j < n; j++)
                {
                    if (strcmp(tok, word[j]) == 0)
                    {
                        reapit[j]++;
                        break;
                    }
                }
                tok = strtok(NULL, " .,!?");
                
            }
            
        }
    }
    free(score);
    free(word);
    free(reapit);
    return 0;
}