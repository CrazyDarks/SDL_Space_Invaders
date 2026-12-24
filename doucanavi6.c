#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE 120

int main(int argc, char *argv[])
{
    if (argc > 3)
    {
        return 1;
    }
    int n = atoi(argv[1]);
    int m = atoi(argv[2]);

    int pamet;
    int pocet;
    char (*mesto)[MAX_LINE] = NULL;



    if (n > 0)
    {
        mesto = malloc((size_t)n * MAX_LINE);
        
    }
    




    return 0;
}