#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void fpe_handler(int sig) {
    const char msg[] = "[Handler] 捕获到 SIGFPE！即将 return 回到出错指令...\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    sleep(1); // 暂停 1 秒，方便肉眼观察死循环，避免刷屏过快
}

int main() {
    struct sigaction sa;
    sa.sa_handler = fpe_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGFPE, &sa, NULL);

    printf("准备触发整数除以 0（按 Ctrl+C 强行终止）...\n");

    // 必须加 volatile，防止编译器在编译期直接优化掉除以 0 的指令
    volatile int a = 10;
    volatile int b = 0;
    volatile int c = a / b; // 触发 SIGFPE，Handler 返回后会反复执行这里

    printf("计算结果: %d\n", c); // 永远不会执行到这里
    return 0;
}