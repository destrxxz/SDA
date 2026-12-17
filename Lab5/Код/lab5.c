#include <stdio.h>

#define M 7
#define N 7

void quickSort(int a[M][N], int col, int left, int right,
               int *comparisons, int *swaps) {
    if (left >= right)
        return;

    int i = left - 1, j = right + 1;
    int pivot = a[(left + right) / 2][col];

    while (1) {
        do {
            i++;
            (*comparisons)++;
        } while (a[i][col] > pivot);

        do {
            j--;
            (*comparisons)++;
        } while (a[j][col] < pivot);

        if (i >= j)
            break;

        int temp = a[i][col];
        a[i][col] = a[j][col];
        a[j][col] = temp;
        (*swaps)++; }

    quickSort(a, col, left, j, comparisons, swaps);
    quickSort(a, col, j + 1, right, comparisons, swaps); }

void printMatrix(int a[M][N]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++)
            printf("%4d ", a[i][j]);

        printf("\n"); } }

int main(void) {
    int a[M][N];
    int comparisons = 0, swaps = 0;

    printf("Enter a %dx%d matrix:\n", M, N);

    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++)
            if (scanf("%d", &a[i][j]) != 1)
                return 1;

    printf("\nOriginal matrix:\n");
    printMatrix(a);

    for (int j = 0; j < N; j++)
        quickSort(a, j, 0, M - 1, &comparisons, &swaps);

    printf("\nSorted matrix:\n");
    printMatrix(a);

    printf("\nComparisons: %d\n", comparisons);
    printf("Swaps: %d\n", swaps);

    return 0; }