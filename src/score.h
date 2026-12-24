#ifndef SCORE_H
#define SCORE_H

#define MAX_HIGHSCORES 5
#define HIGHSCORES_FILE "highscores.txt"

int scores_load(int scores[], int max, const char *filename);
void scores_save(const int scores[], int count, const char *filename);
int scores_add(int scores[], int count, int max, int new_score);

#endif
