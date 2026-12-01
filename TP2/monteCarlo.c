#include <stdio.h>

#define N 1000000
#define REPLICATIONS 10
#define RADIUS 1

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

    for (int i = 0; i < REPLICATIONS; i++) {

        int inside = 0;

        for (int j = 0; j < N; j++) {

            double x = 2.0 * RADIUS * MRG32k3a() - 1.0;
            double y = 2.0 * RADIUS * MRG32k3a() - 1.0;
            double z = 2.0 * RADIUS * MRG32k3a() - 1.0;

            if (x*x + y*y + z*z <= 1.0) {
                inside++;
            }
        }

        double volume = 8.0 * inside / N;

        printf("Replication %d : volume = %.10f\n", i + 1, volume);
    }

    return 0;
}
/*
niveau d'otimisation O2
hachen8@a108pc02L:~/shared/ZZ3/Simulation/TP2$ time ./mc
Replication 1 : volume = 4.1958480000
Replication 2 : volume = 4.1874880000
Replication 3 : volume = 4.1891520000
Replication 4 : volume = 4.1845040000
Replication 5 : volume = 4.1852560000
Replication 6 : volume = 4.1876640000
Replication 7 : volume = 4.1831360000
Replication 8 : volume = 4.1855280000
Replication 9 : volume = 4.1917440000
Replication 10 : volume = 4.1928400000

real    0m0,635s
user    0m0,633s
sys     0m0,001s

niveau d'optimisation O3
hachen8@a108pc02L:~/shared/ZZ3/Simulation/TP2$ time ./mc
Replication 1 : volume = 4.1958480000
Replication 2 : volume = 4.1874880000
Replication 3 : volume = 4.1891520000
Replication 4 : volume = 4.1845040000
Replication 5 : volume = 4.1852560000
Replication 6 : volume = 4.1876640000
Replication 7 : volume = 4.1831360000
Replication 8 : volume = 4.1855280000
Replication 9 : volume = 4.1917440000
Replication 10 : volume = 4.1928400000

real    0m0,641s
user    0m0,639s
sys     0m0,001s
*/