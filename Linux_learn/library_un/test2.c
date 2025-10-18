#include <ncurses.h>

int main()
{
	initscr(); // 初始化屏幕,默认stdscr
	printw("Hello World");// 与printf相似但是打印到虚拟窗口stdscr
	
	refresh();// 需要刷新才能显示到屏幕上
	getch(); // 等待用户输入
	endwin(); // 关闭窗口
    return 0;
}

