#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
/**
 * 
 * 
 *  如何让coredump文件生成在指定路径？
 *  答：cat /etc/sysctl.conf | grep kernel.core
 *     kernel.core_pattern = /tmp/core-%e-%p-%t
 *  如何修改coredump文件的生成路径？
 *  答：sudo vim /etc/sysctl.conf
 *     修改 kernel.core_pattern的值
 *     sudo sysctl -p # 让sysctl的改动生效
 * 
 *  gdb如何调试coredump文件？
 *  答： gdb 可执行文件路径 coredump文件路径
 * 
    # 1. 开启当前终端的 core dump 文件生成权限（默认通常是 0，不生成）
    ulimit -c unlimited

    # 2. 编译时加上 -g，方便后续用 gdb 调试查看堆栈
    g++ -g sig_abort_with_coredump.cc -o abort_demo

    # 3. 运行
    ./abort_demo
 */
void abrt_handler(int sig) {
    // 信号处理函数中必须使用异步信号安全的 write()，不要用 printf()
    const char msg[] = "[Handler] 捕获到 SIGABRT！尝试正常 return...\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = abrt_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGABRT, &sa, NULL);

    printf("主进程准备主动调用 abort()...\n");
    abort(); // 触发 SIGABRT

    // 永远不会执行到这里
    printf("如果看到这行，说明进程活下来了。\n");
    return 0;
}