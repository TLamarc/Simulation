#include <stdio.h>

#define N 1000000
#define REPLICATIONS 10
#define RADIUS 1

extern double tabMT[3 * 10 000 000] ;
//extern double s10, s11, s12, s20, s21, s22;

double MRG32k3a(void);

int main(void)
{
    /*
    s10 = 12345.0;
    s11 = 12345.0;
    s12 = 12345.0;

    s20 = 12345.0;
    s21 = 12345.0;
    s22 = 12345.0;
    */
    for (int i = 0; i < REPLICATIONS; i++) {

        int nb = 0;
        int inside = 0;

        for (int j = 0; j < N; j++) {

            double x = 2.0 * RADIUS * tabMT[nb++] - 1.0;
            double y = 2.0 * RADIUS * tabMT[nb++] - 1.0;
            double z = 2.0 * RADIUS * tabMT[nb++] - 1.0;

            if (x*x + y*y + z*z <= 1.0) {
                inside++;
            }
        }

        double volume = 8.0 * inside / N;

        printf("Replication %d : volume = %.10f\n", i + 1, volume);
    }

    return 0;
}
