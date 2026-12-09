#include "syscall.h"


struct ret_info u_syscall(uint64_t syscall_num, uint64_t arg0, uint64_t arg1, uint64_t arg2,
                uint64_t arg3, uint64_t arg4, uint64_t arg5){
    struct ret_info ret;

    // 把系统调用号与参数放进约定的寄存器，ecall 进入内核
    register uint64_t a0 __asm__("a0") = arg0;
    register uint64_t a1 __asm__("a1") = arg1;
    register uint64_t a2 __asm__("a2") = arg2;
    register uint64_t a3 __asm__("a3") = arg3;
    register uint64_t a4 __asm__("a4") = arg4;
    register uint64_t a5 __asm__("a5") = arg5;
    register uint64_t a7 __asm__("a7") = syscall_num;

    // 内核按 RISC-V ABI 用 a0、a1 返回 struct ret_info
    __asm__ volatile("ecall"
                     : "+r"(a0), "+r"(a1)
                     : "r"(a2), "r"(a3), "r"(a4), "r"(a5), "r"(a7)
                     : "memory");

    ret.a0 = a0;
    ret.a1 = a1;
    return ret;
}