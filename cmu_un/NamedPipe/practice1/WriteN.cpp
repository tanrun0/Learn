#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>

using namespace std;

#define ERR_EXIT(m)         \
    do                      \
    {                       \
        perror(m);          \
        exit(EXIT_FAILURE); \
    } while (0)

int main()
{
    // 创建命名管道
    int m = mkfifo("tp", 0666);
    if (m < 0)
        ERR_EXIT("mkfifo"); // 代表mkfifo这个行为发生错误

    // 打开原有文件
    int infd = open("file1.txt", O_RDONLY);
    if (infd < 0)
        ERR_EXIT("open");

    // 打开命名管道
    int outfd = open("tp", O_WRONLY);
    if (outfd < 0)
        ERR_EXIT("open");

    // 把原有文件的内容输出到命名管道
    char buffer[1024];
    int n;
    while ((n = read(infd, buffer, sizeof(buffer))) > 0) // 当还读到有数据时
    {
        write(outfd, buffer, n);
    }
    close(infd);
    close(outfd);
    return 0;
}
