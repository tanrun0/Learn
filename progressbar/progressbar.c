#include"progressbar.h"
void bar(double total, double cur)
{
    char buffer[101];
    memset(buffer, 0, sizeof(buffer));                                                                                                                                                                       
    char a[4] = "|/-\\";
    double tak = cur / total * 100;

    memset(buffer, sign, (int)tak);
    static int c = 0;
    printf("[%-100s][%.1lf%%][%c]\r", buffer, tak, a[c%4]);
    fflush(stdout);
    c++;
}

