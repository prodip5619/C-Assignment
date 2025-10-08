#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define LINE_MAX 16384
#define MAX_TOKENS 2048

static inline void chomp(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) s[--n] = '\0';
}

int main(void) {
    const char *filename = "input_day2_part1.txt";
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror(filename);
        return 1;
    }

    char line[LINE_MAX];
    long safe_count = 0;

    while (fgets(line, sizeof(line), f)) {
        chomp(line);

        // skip empty or whitespace-only lines
        bool allspace = true;
        for (char *t = line; *t; ++t) if (!isspace((unsigned char)*t)) { allspace = false; break; }
        if (allspace) continue;

        // tokenize numbers on the line
        long values[MAX_TOKENS];
        int n = 0;
        char *tok = strtok(line, " \t");
        while (tok && n < MAX_TOKENS) {
            char *endptr;
            long v = strtol(tok, &endptr, 10);
            if (endptr == tok) { // parse failure, skip this token
                tok = strtok(NULL, " \t");
                continue;
            }
            values[n++] = v;
            tok = strtok(NULL, " \t");
        }

        if (n <= 1) {

            safe_count++;
            continue;
        }

        bool invalid = false;
        bool increasing = true;
        bool decreasing = true;

        for (int i = 0; i < n - 1; ++i) {
            long diff = values[i+1] - values[i];
            long ad = diff < 0 ? -diff : diff;
            if (diff == 0) { invalid = true; break; }
            if (ad < 1 || ad > 3) { invalid = true; break; }
            if (diff > 0) decreasing = false;
            if (diff < 0) increasing = false;
        }

        if (!invalid && (increasing || decreasing)) safe_count++;
    }

    fclose(f);

    printf("Safe reports: %ld\n", safe_count);
    return 0;
}
