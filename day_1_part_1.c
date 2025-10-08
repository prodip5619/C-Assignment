#include <stdio.h>
#include <stdlib.h>

#define MAX_LINES 10000

// comparison function for qsort
int compare(const void *a, const void *b) {
    long x = *(const long *)a;
    long y = *(const long *)b;
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

int main(void) {
    FILE *file = fopen("input_Day1_Part1.txt", "r");
    if (!file) {
        perror("input_Day1_Part1.txt");
        return 1;
    }

    long left[MAX_LINES];
    long right[MAX_LINES];
    int n = 0;

    // read two columns of numbers
    while (fscanf(file, "%ld %ld", &left[n], &right[n]) == 2) {
        n++;
        if (n >= MAX_LINES) break;
    }
    fclose(file);

    // sort both lists
    qsort(left, n, sizeof(long), compare);
    qsort(right, n, sizeof(long), compare);

    // calculate total distance
    long long total = 0;
    for (int i = 0; i < n; i++) {
        long diff = left[i] - right[i];
        if (diff < 0) diff = -diff;
        total += diff;
    }

    printf("Total distance: %lld\n", total);
    return 0;
}

