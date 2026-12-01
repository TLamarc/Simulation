#include <stdio.h>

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

    double checksum = 0.0;

    for (unsigned long long i = 0; i < 1000000000ULL; i++) {
        checksum += MRG32k3a();
    }

    printf("checksum = %a\n", checksum);




    return 0;
}
/*
hachen8@a108pc02L:~/shared/ZZ3/Simulation/TP2$ time ./mrg 
checksum = 500004998.0290972590

real    0m26,825s
user    0m26,818s
sys     0m0,001s

hachen8@a108pc02L:~/shared/ZZ3/Simulation/TP2$ gcc -O2 com.c combmrg2.c -o mrg
hachen8@a108pc02L:~/shared/ZZ3/Simulation/TP2$ time ./mrg 
checksum = 500004998.0290972590

real    0m20,829s
user    0m20,820s
sys     0m0,005s
*/  