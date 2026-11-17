#include <stdio.h>

int main(void) {
    int n;
    double x = 0.5;
    double P = 1.0;
    const double PI = 3.14159265358979323846;

    int odd = 1;
    double sign = -1.0;
    double sum = PI;

    long long operations = 0;

    scanf("%d", &n);

    operations += 6;

    int i = 1;
    operations++;

    while (i <= n) {
        operations++; 

        double term = 1.0 + (sign * 4.0 * x) /
                      (odd * sum);

        operations += 6;

        P *= term;
        operations += 2;

        odd += 2;
        operations += 2;

        sum += 2.0 * PI;
        operations += 3;

        sign = -sign;
        operations += 2;

        i++;
        operations++;

        operations++; 
    }

    operations++; 

    printf("P = %.7lf\n", P);
    printf("Operations = %lld\n", operations);

    return 0; }