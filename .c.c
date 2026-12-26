/* 26GE005 - Project 15. A topic quiz with a second try for missed answers. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL 6
#define SIZE 100

enum Menu { EXIT, PLAY, HISTORY, LEADER };

typedef struct {
    char text[SIZE];
    char option[4][SIZE];
    char key;
    char reason[SIZE];
} Question;

typedef struct {
    char name[21];
    int topic, score;
} Result;

const char topics[6][45] = {
    "Problem solving and algorithms",
    "C programming basics",
    "Control structures, arrays and strings",
    "Functions and modular programming",
    "Pointers and dynamic memory",
    "Structures, unions and file handling"
};

int readLine(FILE *file, char line[], int size);
char choose(const char valid[]);
int selectTopic(void);
int load(int topic, Question q[]);
char ask(const Question *q, int number);
void save(Result r);
void play(Result r);
void records(Result r, int menu);

/* Read one complete line and remove the newline. */
int readLine(FILE *file, char line[], int size) {
    if (fgets(line, size, file) == NULL) return 0;
    int n = strlen(line);
    if (n > 0 && line[n-1] != '\n' && !feof(file)) {
        int ch;
        do {
            ch = fgetc(file);
        } while (ch != '\n' && ch != EOF);
        return -1;
    }
    while (n > 0 && (line[n-1] == '\n' || line[n-1] == '\r'))
        line[--n] = '\0';
    return 1;
}

/* Allow only one choice. Convert lowercase a-d to uppercase. */
char choose(const char valid[]) {
    char s[12];
    while (1) {
        printf("Choice > ");
        int status = readLine(stdin, s, sizeof s);
        if (status == 0) return '\0';
        if (status == 1 && strlen(s) == 1) {
            if (s[0] >= 'a' && s[0] <= 'd')
                s[0] = s[0] - 'a' + 'A';
            if (strchr(valid, s[0]) != NULL) return s[0];
        }
        printf("Enter one of %s.\n", valid);
    }
}

int selectTopic(void) {
    for (int i = 0; i < 6; i++) {
        if (i == 0 || i == 3) printf("\nMODULE %d\n", i/3 + 1);
        printf("%d. %s\n", i+1, topics[i]);
    }
    char c = choose("123456");
    return c ? c - '0' : 0;
}

/* One record has seven lines: prompt, four options, key, reason. */
int load(int topic, Question q[]) {
    char file[] = "topic1.txt";
    file[5] = '0' + topic;
    FILE *fp = fopen(file, "r");
    if (fp == NULL) return 0;
    char line[SIZE];
    for (int i = 0; i < TOTAL; i++) {
        if (readLine(fp, q[i].text, SIZE) != 1 || !q[i].text[0]) break;
        int j;
        for (j = 0; j < 4; j++) {
            if (readLine(fp, q[i].option[j], SIZE) != 1 ||
                !q[i].option[j][0]) break;
        }
        if (j != 4 || readLine(fp, line, SIZE) != 1 ||
            strlen(line) != 1 || !strchr("ABCD", line[0])) break;
        q[i].key = line[0];
        if (readLine(fp, q[i].reason, SIZE) != 1 || !q[i].reason[0]) break;
        if (i == TOTAL-1) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

char ask(const Question *q, int number) {
    printf("\nQ%d. %s\n", number, q->text);
    for (int j = 0; j < 4; j++)
        printf("  %c. %s\n", 'A'+j, q->option[j]);
    return choose("ABCD");
}

void save(Result r) {
    FILE *fp = fopen("scores.txt", "a");
    if (fp == NULL) {
        puts("Cannot open scores.txt.");
        return;
    }
    int written = fprintf(fp, "%s %d %d\n", r.name, r.topic, r.score);
    if (fclose(fp) != 0 || written < 0) puts("Save failed.");
    else puts("First score saved.");
}

void play(Result r) {
    r.topic = selectTopic();
    if (!r.topic) return;
    Question *q = calloc(TOTAL, sizeof(Question));
    if (q == NULL) {
        puts("Memory unavailable.");
        return;
    }
    if (!load(r.topic, q)) {
        puts("Check the topic file. Six complete questions are required.");
        free(q);
        return;
    }

    char answers[TOTAL];
    r.score = 0;
    for (int i = 0; i < TOTAL; i++) {
        answers[i] = ask(&q[i], i+1);
        if (!answers[i]) {
            free(q);
            return;
        }
        if (answers[i] == q[i].key) r.score++;
    }
    printf("\nFIRST ROUND  /  %s\n", topics[r.topic-1]);
    printf("Score %d/%d   Accuracy %.1f%%\n", r.score, TOTAL,
           100.0 * r.score / TOTAL);
    save(r);

    /* Retry only wrong answers. Keep the original score unchanged. */
    if (r.score < TOTAL) {
        puts("Retry missed questions?  1 Yes  0 No");
        if (choose("10") == '1') {
            int fixed = 0;
            for (int i = 0; i < TOTAL; i++) {
                if (answers[i] == q[i].key) continue;
                char second = ask(&q[i], i+1);
                if (!second) break;
                if (second == q[i].key) fixed++;
            }
            printf("Corrected %d of %d mistakes.\n", fixed, TOTAL-r.score);
        }
    }
    puts("\nREVIEW  /  First answers");
    for (int i = 0; i < TOTAL; i++) {
        printf("Q%d  Yours %c  Key %c  %s\n", i+1, answers[i],
               q[i].key, q[i].option[q[i].key-'A']);
        printf("    %s\n", q[i].reason);
    }
    free(q);
}

/* Personal history or the first player to reach the topic high score. */
void records(Result r, int menu) {
    Result row, best = { "", 0, -1 };
    if (menu == LEADER) {
        r.topic = selectTopic();
        if (!r.topic) return;
    }
    FILE *fp = fopen("scores.txt", "r");
    if (fp == NULL) {
        puts("No readable scores yet.");
        return;
    }
    char line[SIZE];
    while (fgets(line, SIZE, fp)) {
        if (sscanf(line, "%20s %d %d", row.name, &row.topic, &row.score) != 3)
            continue;
        if (row.topic < 1 || row.topic > 6 || row.score < 0 ||
            row.score > TOTAL) continue;
        if (menu == HISTORY) {
            if (strcmp(row.name, r.name) != 0) continue;
            printf("%s  %d/%d\n", topics[row.topic-1], row.score, TOTAL);
        } else if (row.topic != r.topic) continue;
        if (row.score > best.score) best = row;
    }
    fclose(fp);
    if (best.score < 0) puts("No matching scores.");
    else if (menu == HISTORY) printf("Personal best %d/%d\n", best.score, TOTAL);
    else printf("%s leader: %s  %d/%d\n", topics[r.topic-1], best.name,
                best.score, TOTAL);
}

int main(void) {
    Result player = { "", 0, 0 };
    char name[32];
    puts("QUIZMASTER PRO  /  26GE005  /  C REVISION");
    printf("Player name (one word, max 20 characters) > ");
    if (readLine(stdin, name, sizeof name) != 1 || !name[0] ||
        strlen(name) > 20 || strpbrk(name, " \t\v\f\r\n")) {
        puts("Use a single short alias.");
        return 1;
    }
    strcpy(player.name, name);
    while (1) {
        puts("\n1 Quiz   2 My history   3 Topic leader   0 Exit");
        char c = choose("0123");
        if (!c) break;
        switch (c - '0') {
            case PLAY: play(player); break;
            case HISTORY: records(player, HISTORY); break;
            case LEADER: records(player, LEADER); break;
            case EXIT: return 0;
        }
    }
    return 0;
}
