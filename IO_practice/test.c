#include <stdio.h>
#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

// C 语言文件接口回顾
// int main()
// {
//     FILE* fp1 = fopen("log1.txt", "w");
//     FILE* fp2 = fopen("log2.txt", "a");
//     if(fp1 == NULL) printf("log1.txt 打开失败\n");
//     if(fp2 == NULL) printf("log2.txt 打开失败\n");
//     char* str1 = (char *)"测试写入\n";
//     fwrite(str1, strlen(str1), 1, fp1);
//     fwrite(str1, strlen(str1), 1, fp2);
//     fclose(fp1);
//     fclose(fp2);
//     return 0;
// }
//
// int main()
// {
//     FILE* fp = fopen("log2.txt", "r");
//     if(fp == NULL) printf("打开文件失败");
//     
// 
//     char* str1 = (char *)"测试写入\n";
//     char buff[1024];
//     while(1)
//     {
//         // 这里每次读都是覆盖写buff的，但是我们及时打印出来
//         int s = fread(buff, 1, sizeof(str1), fp); // 这里每次读一个char，方便后续设置 '\0'
//         if(s > 0)
//         {
//             buff[s] = 0;
//             printf("%s", buff);
//         }
//         if(feof(fp))
//             break;
//     }
//     return 0;
// }
//
// 系统文件接口
// int main()
// {
//     int fd = open("log.txt", O_WRONLY | O_CREAT | O_APPEND, 0666); // 这个打开的效果就相当于 C 语言库函数的直接 mode 为 a
//     const char* str = (char*)"hello world!\n";
//     write(fd, str, strlen(str)); // 不写入 '\0'
//     char fd_str[20];
//     sprintf(fd_str, "%d\n", fd);  // 转换为文本
//     write(fd, fd_str, strlen(fd_str));
//     close(fd);
//     return 0;
// }
//
//
// int main()
// {
//     int fd = open("log.txt", O_WRONLY | O_CREAT, 0666);
//     dup2(fd, 1);
//     printf("hello world!\n");
//     return 0;
// }
// 
// int main()
// {
//     close(1);
//     int fd = open("log.txt", O_WRONLY | O_CREAT, 0666);
//     printf("hello world!\n");
//     close(1);
//     return 0;
// }
//

#include <stdio.h>
#include <string.h>
int main()
{
    const char *msg0="hello printf\n";
    const char *msg1="hello fwrite\n";
    const char *msg2="hello write\n";
    printf("%s", msg0);
    fwrite(msg1, strlen(msg0), 1, stdout);
    write(1, msg2, strlen(msg2));
    fork();
    return 0;
}
