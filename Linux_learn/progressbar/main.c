#include"progressbar.h"
typedef void(* callback)(double, double);

void download(callback cb, double total, double speed)
{
    double cur = 0.0;
    while(cur <= total)
    {
        cb(total, cur);
        usleep(50000);
        cur += speed;
    }
    printf("\n下载完成\n");
}

int main()
{
    download(bar, 1024.0, 2.0);
    // download(bar, 1523.0, 3.0);
    return 0;
} 

