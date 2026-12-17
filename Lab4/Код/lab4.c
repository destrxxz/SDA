#include <stdio.h>

int search1(const double row[], int n, int *steps) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;
        double value = row[mid];
        (*steps)++;

        if (value > 5)
            left = mid + 1;
        else if (value < 0)
            right = mid - 1;
        else
            return mid; }

    return -1; }

int search2(const double row[], int n, int *steps) {
    int left = 0, right = n - 1;

    while (left < right) {
        int mid = (left + right) / 2;
        (*steps)++;

        if (row[mid] > 5)
            left = mid + 1;
        else
            right = mid; }

    (*steps)++;

    if (row[left] >= 0 && row[left] <= 5)
        return left;

    return -1; }

int linearSearch(const double row[], int n, int *steps) {
    for (int j = 0; j < n; j++) {
        (*steps)++;

        if (row[j] >= 0 && row[j] <= 5)
            return j; }

    return -1; }

int main(void) {
    double a[10][10];
    int m, n;

    printf("Enter rows and columns: ");

    if (scanf("%d %d", &m, &n) != 2 ||
        m < 1 || m > 10 || n < 1 || n > 10)
        return 1;

    printf("Enter matrix in descending row order:\n");

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (scanf("%lf", &a[i][j]) != 1)
                return 1;

    printf("\nMatrix:\n");

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            printf("%7g ", a[i][j]);

        printf("\n"); 
    }

    for (int method = 1; method <= 3; method++) {
        int steps = 0, col = -1, row = -1;

        for (int i = 0; i < m; i++) {
            if (method == 1)
                col = search1(a[i], n, &steps);
            else if (method == 2)
                col = search2(a[i], n, &steps);
            else
                col = linearSearch(a[i], n, &steps);

            if (col != -1) {
                row = i;
                break; } }

        if (method == 3)
            printf("\nLinear search:\n");
        else
            printf("\nAlgorithm %d:\n", method);

        if (row != -1)
            printf("Found %g at row %d, column %d\n",
                   a[row][col], row + 1, col + 1);
        else
            printf("Not found\n");

        printf("Steps: %d\n", steps);
    }

    return 0; }