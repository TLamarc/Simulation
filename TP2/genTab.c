#include <stdio.h>
#define N 30000000

extern double s10, s11, s12, s20, s21, s22;

double MRG32k3a(void);


int main(void)
{
    s10 = 12345.0;
    s11 = 12345.0;
    s12 = 12345.0;

    s20 = 12345.0;
    s21 = 12345.0;
    s22 = 12345.0;

    printf("double tabMT[] = {\n");

    for (long i = 0; i < N; i++) {
        printf("%.10f,\n", MRG32k3a());
    }

    printf("};\n");

    return 0;
}