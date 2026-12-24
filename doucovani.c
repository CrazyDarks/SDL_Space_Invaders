#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 128

int main(int argc, char *argv[]) {
    if (argc != 2) {
        return 1;
    }

    int n = atoi(argv[1]);

    // 1. Два паралельні масиви через malloc (БЕЗ VLA і БЕЗ struct)
    char (*names)[MAX_LINE] = NULL;
    int *prices = NULL;
    if (n > 0) {
        names = malloc((size_t)n * MAX_LINE);      // масив із n рядків
        prices = malloc((size_t)n * sizeof(int));  // масив із n цілих чисел
        if (names == NULL || prices == NULL) {
            free(names);
            free(prices);
            return 1;
        }
    }

    char line[MAX_LINE];

    // 2. Читаємо n рядків прайсу (напр. "Chleb,35\n")
    for (int i = 0; i < n; i++) {
        fgets(line, MAX_LINE, stdin);
        line[strcspn(line, "\r\n")] = '\0';   // відрізаємо '\n' у кінці

        char *comma = strchr(line, ',');      // знаходимо кому
        *comma = '\0';                        // ставимо '\0' НА МІСЦЕ коми
        strcpy(names[i], line);               // ліва частина ("Chleb") -> у names[i]
        prices[i] = atoi(comma + 1);          // права частина ("35") -> у prices[i]
    }

    // 3. Читаємо покупки до кінця файлу (EOF)
    int total = 0;
    while (fgets(line, MAX_LINE, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';   // відрізаємо '\n'

        for (int j = 0; j < n; j++) {
            if (strcmp(line, names[j]) == 0) { // точний збіг рядків
                total += prices[j];            // беремо готову ціну під тим самим індексом j
                break;
            }
        }
    }

    printf("Celkem: %d\n", total);

    // 4. Звільняємо пам'ять
    free(names);
    free(prices);
    return 0;
}