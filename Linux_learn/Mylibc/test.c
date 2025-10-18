#include "mystdio.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main()
{
    MYFILE* fp = myfopen("./log.txt", "a");
    if(fp == NULL)
    {
        printf("打开失败");
        return 1;
    }
    int cnt = 3;
    while(cnt)
    {
        printf("write %d\n", cnt);
        char buffer[64];
        snprintf(buffer, sizeof(buffer),"hello message, number is : %d\n", cnt);
        cnt--;
        myfwrite(buffer, strlen(buffer), fp);
        myfflush(fp);
        sleep(1);
    }
    myfclose(fp);
    return 0;
}
