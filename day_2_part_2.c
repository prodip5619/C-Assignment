#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define LINE_MAX 16384
#define MAX_TOKENS 4096

static inline void chomp(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) s[--n] = '\0';
}

bool is_safe_skip(const long vals[], int n, int skip) {
    int kept = 0;
    int prev_index = -1;
    bool increasing = true;
    bool decreasing = true;

    for (int i = 0; i < n; ++i) {
        if (i == skip) continue;
        if (prev_index == -1) {
            prev_index = i;
            kept++;
            continue;
        }
        long diff = vals[i] - vals[prev_index];
        long ad = diff < 0 ? -diff : diff;
        if (diff == 0) return false;          // equal adjacent = not allowed
        if (ad < 1 || ad > 3) return false;   // diff out of [1,3]
        if (diff > 0) decreasing = false;
        if (diff < 0) increasing = false;
        prev_index = i;
        kept++;
    }

    if (kept <= 1) return true; // 0 or 1 element = trivially safe
    return (increasing || decreasing);
}

int main(void) {
    const char *filename = "input_day2_part2.txt";
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror(filename);
        return 1;
    }

    char line[LINE_MAX];
    long safe_count = 0;

    while (fgets(line, sizeof(line), f)) {
        chomp(line);

        // skip empty / whitespace-only lines
        bool allspace = true;
        for (char *p = line; *p; ++p) {
            if (!isspace((unsigned char)*p)) { allspace = false; break; }
        }
        if (allspace) continue;

        // parse numbers on the line
        long vals[MAX_TOKENS];
        int n = 0;
        char *tok = strtok(line, " \t");
        while (tok && n < MAX_TOKENS) {
            char *endptr;
            long v = strtol(tok, &endptr, 10);
            if (endptr == tok) {
                tok = strtok(NULL, " \t");
                continue;
            }
            vals[n++] = v;
            tok = strtok(NULL, " \t");
        }

        if (n <= 1) { // trivially safe
            safe_count++;
            continue;
        }

        // If already safe (no skip), count it
        if (is_safe_skip(vals, n, -1)) {
            safe_count++;
            continue;
        }

        // Otherwise try removing exactly one element
        bool ok = false;
        for (int skip = 0; skip < n; ++skip) {
            if (is_safe_skip(vals, n, skip)) { ok = true; break; }
        }
        if (ok) safe_count++;
    }

    fclose(f);

    printf("Part 2 - Safe reports with Problem Dampener: %ld\n", safe_count);
    return 0;
}
