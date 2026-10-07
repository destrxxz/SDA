#include <stdio.h>
int main(void){
    double x, y;
    scanf("%lf", &x);
    if (x <= -10) {
        y = -x * x * x / 7 + 10;
        printf("y = %lf\n", y);
    } else if (x < 0) {
        printf("Function not defined\n");
    } else if (x < 7) {
        y = -6 * x * x + 8;
        printf("y = %lf\n", y);
    } else if (x < 11) {
        printf("Function not defined\n");
    } else {
        y = -x * x * x / 7 + 10;
        printf("y = %lf\n", y); }
    return 0;}