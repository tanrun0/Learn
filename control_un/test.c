#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
//int main()
//{
// 	printf("hello world\n");
// 	return 2;

// 	printf("test");
// 	_exit(3);
//
//}
// int main() {
//     pid_t pid = fork();
//     if (pid == -1) {
//         perror("fork");
//         return 1;
//     } else if (pid == 0) {
//         // 子进程
//         // sleep(5);
//         exit(42);
//     } else {
//         // 父进程
//         int status;
//         sleep(5);
//         pid_t result = waitpid(pid, &status, 0);
//         if (result == -1) {
//             perror("waitpid");
//             return 1;
//         }
// 	if(WIFEXITED(status)) // 正常退出
// 	{
// 
// 		// 使用宏获取退出码
//         	printf("子进程正常退出，退出状态码: %d\n", WEXITSTATUS(status));
//         	
// 		// 使用位运算操作获得退出码
//         	printf("子进程正常退出，退出状态码：%d\n", (status >> 8) & 0xff);
// 	
// 	}
// 	else if(WIFSIGNALED(status))
// 	{
// 
// 		// 用信号杀掉进程，位操作获取异常退出的信号码
// 		printf("子进程异常退出，退出信号编号：%d\n", status & 0x7f);
// 
// 		// 用宏获取异常退出的信号码
// 		printf("子进程异常退出，退出信号编号：%d\n", WTERMSIG(status));
// 	}
//     }
//     return 0;
// }
// int main() {
//     pid_t pid = fork();
//     if (pid == -1) {
//         perror("fork");
//         return 1;
//     } else if (pid == 0) {
//         // 子进程
//         sleep(5);
//         exit(0);
//     } else {
//         // 父进程
//         int status;
//         pid_t result;
//         do {
//             result = waitpid(pid, &status, WNOHANG);
//             if (result == 0) {
//                 printf("子进程还在运行，继续做其他事情...\n");
//                 sleep(1);
//             }
//         } while (result == 0);
//         if (result == -1) {
//             perror("waitpid");
//             return 1;
//         }
//         if (WIFEXITED(status)) {
//             printf("子进程正常退出，退出状态码: %d\n", WEXITSTATUS(status));
//         }
//     }
//     return 0;
// }
//
int main()
{
	int ret = fork();
	if(ret == 0)
	{
		// child
		char * argv[] = {"printenv", NULL};
		if(putenv("NEWVALUE=123456") != 0)
			return -1;
		printf("这是子进程, PID是:%d\n",getpid());
		printf(" 程序切换，调用 printenv 查看环境变量\n");
		extern char** environ;
		execve("/usr/bin/printenv", argv, environ);
		printf("如果切换成功，这条语句不会被执行\n");
		exit(42);
	}
	waitpid(ret, NULL, 0);
	return 0;
}


