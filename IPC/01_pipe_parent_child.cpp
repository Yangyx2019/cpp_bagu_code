// 匿名管道：父进程写，子进程读。先 pipe，再 fork，子进程才能继承管道。
/**
 * 首先pipe在父进程创建了两个fd，fd[0]负责读 fd[1]负责写，读写的是内核中存放字节的缓冲区
 * 所以进程内的线程可以一个线程读一个线程写实现线程间通信
 * 
 * 这里展示的是利用fork和pipe函数实现父子进程的通信
 * 子进程复制了fd数组，它同样可以和父进程一样对fd[0]和fd[1]操作内存读写，这时候读写的仍然是同一份
 * 内核缓冲区
 * 
 * 为什么只能用于父子进程呢？
 * 因为fd是一个进程级的编号，不同进程的fd相同未必表示的是同一个文件，所以其他进程就算拿到了fd0和fd1
 * 的值也不能操作那一片内核中的缓冲区，但是子进程有这个特权。
 */
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];
    if (pipe(fd) == -1) { perror("pipe"); return 1; }
    pid_t pid = fork();
    if (pid == -1) { perror("fork"); return 1; }

    if (pid == 0) {
        // fork之后有两个地方可以写一个在父进程一个在子进程，
        // 子进程不用写端，必须关闭，否则自己会阻止 EOF 出现。
        // 写端都关闭了read的时候才会read到EOF
        close(fd[1]);  
        char buf[64];
        ssize_t n;
        while ((n = read(fd[0], buf, sizeof(buf))) > 0)
            printf("子进程收到: %.*s\n", static_cast<int>(n), buf);
        // read 返回 0：所有写端都关闭了。返回 -1：发生错误。
        if (n == -1) { perror("read"); return 1; }
        close(fd[0]);
    } else {
        close(fd[0]);
        if (write(fd[1], "hello", 5) != 5) { perror("write"); return 1; }
        close(fd[1]);  // 先关闭写端，子进程才能结束 read 循环。
        waitpid(pid, nullptr, 0);  // 回收子进程。
    }
}
