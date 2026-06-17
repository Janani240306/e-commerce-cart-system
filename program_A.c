#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char label[105];
    int weight;
} Goodie;

typedef struct {
    char label[105];
} Ship;

int compare_labels(const void *a, const void *b) {
    return strcmp(((Ship *)a)->label, ((Ship *)b)->label);
}

long long calculate_cost(Goodie g[], int n, Ship s[], int m) {
    long long total = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (strcmp(g[i].label, s[j].label) == 0) {
                long long dist = (i + 1) + (j + 1);
                total += g[i].weight * dist;
                break;
            }
        }
    }
    return total;
}

int next_permutation(Ship *a, int n) {
    int i = n - 2;
    while (i >= 0 && strcmp(a[i].label, a[i + 1].label) >= 0) i--;
    if (i < 0) return 0;
    int j = n - 1;
    while (strcmp(a[i].label, a[j].label) >= 0) j--;
    Ship temp = a[i];
    a[i] = a[j];
    a[j] = temp;
    for (int l = i + 1, r = n - 1; l < r; l++, r--) {
        Ship tmp = a[l];
        a[l] = a[r];
        a[r] = tmp;
    }
    return 1;
}

int main() {
    int n, k;
    if (scanf("%d", &n) != 1) return 0;

    Goodie g[n];
    for (int i = 0; i < n; i++)
        scanf("%s %d", g[i].label, &g[i].weight);
    scanf("%d", &k);

    Ship ships[105];
    int m = 0;
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < m; j++)
            if (strcmp(ships[j].label, g[i].label) == 0)
                { found = 1; break; }
        if (!found)
            strcpy(ships[m++].label, g[i].label);
    }

    qsort(ships, m, sizeof(Ship), compare_labels);

    long long min_cost = -1;
    do {
        long long c = calculate_cost(g, n, ships, m);
        if (min_cost == -1 || c < min_cost)
            min_cost = c;
    } while (next_permutation(ships, m));

    qsort(ships, m, sizeof(Ship), compare_labels);

    int count = 0;
    do {
        long long c = calculate_cost(g, n, ships, m);
        if (c == min_cost) {
            count++;
            if (count == k) {
                printf("%lld\n", c);
                for (int i = 0; i < m; i++) {
                    if (i > 0) printf(" ");
                    printf("%s", ships[i].label);
                }
                printf("\n"); // ✅ single newline at end
                return 0;
            }
        }
    } while (next_permutation(ships, m));

    return 0;
}


