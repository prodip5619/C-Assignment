#include <stdio.h>
#include <stdlib.h>

#define MAX_LINES 10000

int main(void) {
    FILE *file = fopen("input_day1_part2.txt", "r");
    if (!file) {
        perror("input_day1_part2.txt");
        return 1;
    }

    long left[MAX_LINES];
    long right[MAX_LINES];
    int n = 0;


    while (fscanf(file, "%ld %ld", &left[n], &right[n]) == 2) {
        n++;
        if (n >= MAX_LINES) break;
    }
    fclose(file);

    // find maximum value in right list
    long max_val = right[0];
    for (int i = 1; i < n; ++i)
        if (right[i] > max_val)
            max_val = right[i];

    // build frequency table for right-hand numbers
    long *freq = calloc(max_val + 1, sizeof(long));
    if (!freq) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < n; ++i)
        if (right[i] >= 0 && right[i] <= max_val)
            freq[right[i]]++;

    // compute similarity score
    long long similarity = 0;
    for (int i = 0; i < n; ++i)
        if (left[i] >= 0 && left[i] <= max_val)
            similarity += left[i] * freq[left[i]];

    printf("Day 1 - Part 2 (Similarity Score): %lld\n", similarity);

    free(freq);
    return 0;
}
