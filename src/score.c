#include "score.h"
#include <stdio.h>

int scores_add(int scores[], int count, int max, int new_score) {
    if (new_score <= 0 || max <= 0) {
        return count;
    }

    int pos = count;
    for (int i = 0; i < count; i++) {
        if (new_score > scores[i]) {
            pos = i;
            break;
        }
    }

    if (pos >= max) {
        return count;
    }

    if (count < max) {
        count++;
    }

    for (int i = count - 1; i > pos; i--) {
        scores[i] = scores[i - 1];
    }

    scores[pos] = new_score;
    return count;
}

int scores_load(int scores[], int max, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        return 0;
    }

    int count = 0;
    int val = 0;
    while (fscanf(f, "%d", &val) == 1) {
        count = scores_add(scores, count, max, val);
    }

    fclose(f);
    return count;
}

void scores_save(const int scores[], int count, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(f, "%d\n", scores[i]);
    }

    fclose(f);
}
