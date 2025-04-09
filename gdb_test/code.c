#include<stdio.h>

int sum(int n)
{
        int flag = 0;
        int s = 0;
        for(int i = 1; i <= n; i++)
        {
                s += i;
        }
        return s * flag;
}

int main()
{
        int a = 1;
        int b = 2;
        int c = 3;
        int n = 100;
        printf("倒数%d %d %d, 开始测试\n",c,b,a );
        printf("计算 1-%d 的数字的求和：\n",n);
        int result = sum(n);
        printf("结果是：%d, 恭喜你完成测试\n",result);
        return 0;
}
