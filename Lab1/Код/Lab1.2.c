#include <stdio.h>
int main(void){
    double x, y;
    scanf("%lf", &x);
    if (x >= 0 && x < 7) {
        y = -6 * x * x + 8;
        printf("y = %lf\n", y);
    } else if (x <= -10 || x >= 11) {
        y = -x * x * x / 7 + 10;
        printf("y = %lf\n", y);
    } else {
        printf("Function not defined\n"); }
    return 0;}