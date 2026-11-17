#include <stdio.h>

int main(void) {
    int n;
    double x = 0.5;
    double P = 1.0;
    const double PI = 3.14159265358979323846;
    long long operations = 0;

    scanf("%d", &n);

    operations += 3; 

    int i = 1;
    operations++; 

    while (i <= n) {
        operations++; 

        double sum = 0.0;
        operations++; 

        int j = 1;
        operations++; 

        while (j <= 2 * i - 1) {
            operations += 3;

            sum += PI;
            operations += 2;
            j++;
            operations++; 

            operations++; }

        operations += 3;

        double sign;

        operations += 2;

        if (i % 2 == 0) {
            sign = 1.0;
            operations++; }
        else {
            sign = -1.0;
            operations++; }

        double term = 1.0 + (sign * 4.0 * x) /
                      ((2.0 * i - 1.0) * sum);

        operations += 8;

        P *= term;
        operations += 2;

        i++;
        operations++;

        operations++; 
    }

    operations++;

    printf("P = %.7lf\n", P);
    printf("Operations = %lld\n", operations);

    return 0; }