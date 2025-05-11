#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<sys/wait.h>
#include<iostream>
#include<unistd.h>
#include<stdio.h>
#include<cstring>
#include<string>
#include<cstdlib>

using namespace std;

// 命令行参数表
#define MAX_ARGC 128
char* argv[MAX_ARGC];
int argc = 0;

// 最近一个程序的返回码
int lastcode = 0;

#define MAX_ENVS 100

// 全局环境变量表
char* env[MAX_ENVS];
int env_nums = 0;

#define MAX_P 100 // 最长路径长
char CWD[MAX_P];

// 及时更新环境变量PWD
char PWD[MAX_P];
char OLDPWD[MAX_P];

// 全局变量与重定向有关
#define NoneRedir 0
#define InputRedir 1
#define OutputRedir 2
#define AppRedir 3
int redir = NoneRedir;
char *filename = nullptr;

const char* GetName()
{
    char* user = getenv("USER");
    return user == NULL? "None" : user;
}

const char* GetPwd()
{
    // 因为在我们 chdir 改变工作路径以后，shell先获取变化，然后才会更新环境变量
    char* pwd = getenv("PWD");
    return pwd == NULL? "None" : pwd;
}

const char* GetHost() {
    static char hostname[128]; // 这个要设置成全局的，不然不能返回cosnt
    if (gethostname(hostname, sizeof(hostname)) == 0) {
        return hostname;
    }
    return "None";
}

const char* GetHome()
{
    char* home = getenv("HOME");
    return home == NULL? "None" : home;
}

void PrintCommandPrompt()
{
    char Prompt[128];
    memset(Prompt, 0, sizeof(Prompt));
    snprintf(Prompt, sizeof(Prompt), "%s@%s:%s# ", GetName(), GetHost(), GetPwd());
    printf("%s", Prompt);
}

bool GetCommand(char* buffer, int size) // 获取用户输入的命令
{
    char* s = fgets(buffer, size, stdin); // 当输入内容小于size - 1，有多少读多少，当输入内容大于size - 1，读size - 1个【末尾都加 \0】
    if(s == NULL) return false;
    s[strlen(buffer) - 1] = 0; // 清理\n （strlen也会计算 \n 的长度）
    if(strlen(buffer) == 0) return false;
    return true;
}

bool CommandParse(char* command) // 得到argv命令行参数表
{
    argc = 0;
    argv[argc++] = strtok(command, " "); // strtok按字符串将字符切割，把分割字符替换成 \0，当没有分隔符的时候返回整个字符串，当最后一个字符串也遍历了，就返回NULL
    while(bool(argv[argc++] = strtok(nullptr," "))); // 实际 argc 会比参数个数大1
    argc--;
    return argc > 0? true: false;
}

void printargv()
{
    int i = 0;
    while(argv[i])
    {
        printf("argv[%d]->%s\n", i, argv[i]);
        i++;
    }
}


void InitEnv()
{
    memset(env, 0, sizeof(env));
    env_nums = 0;
    extern char** environ;
    
    // 获取环境变量
    for(int i = 0; environ[i]; i++)
    {
        env[i] = (char*)malloc(strlen(environ[i]) + 1); // 多开一个bit放\0
        strcpy(env[i], environ[i]);
        env_nums++;
    }
    env[env_nums++] = (char*)"myvalue=12345";
    env[env_nums] = NULL;

    // 加载环境变量
    for(int i = 0; env[i]; i++)
    {
        putenv(env[i]); // 这里对于已经存在的环境变量，putenv会更新。
    }
    environ = env;
    // 上面模拟从配置文件加载的过程
}

// 实现 Cd命令
bool Cd()
{
    memset(PWD, 0, sizeof(PWD));
    if(argc == 1)
    {
        string home = GetHome();
        if(home.empty()) return true;
        snprintf(OLDPWD, sizeof(OLDPWD), "OLDPWD=%s", getcwd(CWD, sizeof(CWD))); // 在更新路径之前记录OLDPWD
        putenv(OLDPWD);
        chdir(home.c_str());
        snprintf(PWD, sizeof(PWD), "PWD=%s", home.c_str());
        putenv(PWD);
    }
    else
    {
        string where = argv[1];
        if(where == "-")
        {
            char* oldpwd = getenv("OLDPWD");
            if(oldpwd == NULL) return true;
            snprintf(OLDPWD, sizeof(OLDPWD), "OLDPWD=%s", getcwd(CWD, sizeof(CWD))); // 在更新路径之前记录OLDPWD
            putenv(OLDPWD);
            chdir(getenv("OLDPWD"));
            snprintf(PWD, sizeof(PWD), "PWD=%s", oldpwd);
            putenv(PWD);
        }
        else if(where == "~")
        {
            string home = GetHome();
            if(home.empty()) return true;
            snprintf(OLDPWD, sizeof(OLDPWD), "OLDPWD=%s", getcwd(CWD, sizeof(CWD))); // 在更新路径之前记录OLDPWD
            putenv(OLDPWD);
            chdir(home.c_str());
            snprintf(PWD, sizeof(PWD), "PWD=%s", home.c_str());
            putenv(PWD);
        }
        else
        {
            snprintf(OLDPWD, sizeof(OLDPWD), "OLDPWD=%s", getcwd(CWD, sizeof(CWD))); // 在更新路径之前记录OLDPWD
            putenv(OLDPWD);
            chdir(where.c_str());
            snprintf(PWD, sizeof(PWD), "PWD=%s", where.c_str());
            putenv(PWD);
        }
    }

    return true;
}


bool Echo()
{
    if(argc == 1) return false;
    string s = argv[1];
    if(s == "$?")
        printf("%d\n", lastcode);
    else if(s[0] == '$')
    {
        string ss = "";
        for(int i = 1; i < s.size(); i++)
            ss += s[i];
        if(getenv(ss.c_str()))
            printf("%s\n",getenv(ss.c_str()));
        else return false;
    }
    else
    {
        string ss = "";
        int i = 1;
        while(argv[i])
        {
            string tmp = argv[i];
            ss += tmp + " ";
            i++;
        }
        printf("%s\n", ss.c_str());    
    }
    return true;
}


bool CheckAndExecBuiltin()
{
    string cmd = argv[0];
    // 识别内建命令
    if(cmd == "cd")
        Cd();
    else if(cmd == "echo")
        Echo();
    else
    {
        return false;
    }
    return true;
}

char* TrimSpace(char* pos)
{
    while(isspace(*pos))
        pos++;
    return pos;
}

void ParseRedir(char command_buffer[], int len)
{
    int end = len - 1;
    while(end >= 0)
    {
        if(command_buffer[end] == '<')
        {
            redir = InputRedir;
            command_buffer[end] = 0;
            filename = TrimSpace(&command_buffer[end] + 1);
            break;
        }
        else if(command_buffer[end] == '>')
        {
            if(command_buffer[end-1] == '>')
            {
                redir = AppRedir;
                command_buffer[end] = 0;
                command_buffer[end-1] = 0;
                filename = TrimSpace(&command_buffer[end] + 1);
                break;
            }
            else
            {
                redir = OutputRedir;
                command_buffer[end] = 0;
                filename = TrimSpace(&command_buffer[end] + 1);
                break;
            }
        }
        else
        {
            end--;
        }
    }
}

void DoRedir()
{
    if(redir == InputRedir)
    {
        if(filename)
        {
            int fd = open(filename, O_RDONLY);
            if(fd < 0) exit(2);
            dup2(fd, 0);
        }
        else exit(1);
    }
    else if(redir == OutputRedir)
    {
        if(filename)
        {
            int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0666);
            if(fd < 0) exit(4);
            dup2(fd, 1);
        }
        else exit(3);
    }
    else if(redir == AppRedir)
    {
        if(filename)
        {
            int fd = open(filename, O_CREAT | O_WRONLY | O_APPEND, 0666);
            if(fd < 0) exit(6);
            dup2(fd, 1);  
        }
        else exit(5);
    }
    else
    {}
}

int Execute()
{
    pid_t ret = fork();
    if(ret == 0)
    {
        DoRedir();
        execvp(argv[0], argv);
        exit(1); // 如果没调成功，返回码为 1 代表返回结果不正确
    }
    // father
    // 这里实现 echo $? 功能
    int status = 0;  
    pid_t id = waitpid(ret, &status, 0);
    if(id > 0)
    {
        lastcode = WEXITSTATUS(status);
    }
    return 0;
}

int main()
{
    InitEnv(); // 环境变量导入以后，后续每一次操作后都应该及时更新
    while(1)
    {

        // 1. 打印提示符
        PrintCommandPrompt();
        
        // 2. 读取用户输入的命令
        char command[512];
        if(!GetCommand(command, sizeof(command)))
            continue;
        // printf("%s\n",command);

        // 查看是否是重定向命令
        ParseRedir(command, strlen(command)); // 如果是，则此时filename 和 redir 被改，后续执行命令的时候就会改变IO的文件

        // 3. 分析指令，即：得到命令行参数表
        if(!CommandParse(command))
            continue;
        
        // 4. 处理内建命令
        if(CheckAndExecBuiltin())
            continue; // 如果是内建，判断的时候就执行完了，然后返回
        
        // 5. 执行指令
        Execute();
    }
    return 0;
}

