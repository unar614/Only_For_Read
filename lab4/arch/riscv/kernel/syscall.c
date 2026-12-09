#include "syscall.h"

#include "task_manager.h"
#include "stdio.h"
#include "defs.h"


struct ret_info syscall(uint64_t syscall_num, uint64_t arg0, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5) {
    struct ret_info ret = {0, 0};
    switch (syscall_num) {
    // 64: write(unsigned int fd, const char *buf, size_t count)
    case SYS_WRITE: {
        const char *buf = (const char *)arg1;
        for (uint64_t i = 0; i < arg2; ++i) {
            putchar(buf[i]);
        }
        // 返回实际写出的字符数
        ret.a0 = arg2;
        break;
    }
    // 172: getpid()
    case SYS_GETPID:
        ret.a0 = getpid();
        break;
    default:
        printf("Unknown syscall! syscall_num = %d\n", syscall_num);
        while(1);
        break;
    }
    return ret;
}