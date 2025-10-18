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

    // 打开命名管道
    int infd = open("tp", O_RDONLY);
    if(infd < 0) 
        ERR_EXIT("open");

    // 打开要写入的文件
    int outfd = open("file2.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
    if (outfd < 0)
        ERR_EXIT("open");
    
    // 把命名管道的内容写到要拷贝到的文件
    char buffer[1024];
    int n;
    while((n = read(infd, buffer, sizeof(buffer))) > 0) // 当还读到有数据时
    {
        write(outfd, buffer, n);
    }
    close(infd);
    close(outfd);

    // 删除命名管道
    unlink("tp");
    return 0;
}
