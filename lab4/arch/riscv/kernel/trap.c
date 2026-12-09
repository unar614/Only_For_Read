#include "defs.h"
#include "sched.h"
#include "test.h"
#include "syscall.h"
#include "stdio.h"

void handler_s(uint64_t cause, uint64_t epc, uint64_t sp) {
  // interrupt
  if (cause >> 63 == 1) {
    // supervisor timer interrupt
    if (cause == 0x8000000000000005) {
      asm volatile("ecall");
      ticks++;
      if (ticks % 10 == 0) {
        do_timer();
      }
    }
  }
  // exception
  else if (cause >> 63 == 0) {
    // instruction page fault
    if (cause == 0xc) {
      printf("Instruction page fault! epc = 0x%016lx\n", epc);
      while (1);
    }
    // load page fault
    else if (cause == 0xd) {
      printf("Load page fault! epc = 0x%016lx\n", epc);
      while (1);
    }
    // Store/AMO page fault
    else if (cause == 0xf) {
      printf("Store/AMO page fault! epc = 0x%016lx\n", epc);
      while (1);
    }
    // environment call from U-mode
    // 进入 handler_s 前 entry.S 已把陷阱上下文保存在栈上，sp 即该上下文的基址
    // 布局：ra,t0,t1,t2,a0..a7,t3..t6,sepc，共 17 项，每项 8 字节
    else if (cause == 8) {
      uint64_t *regs = (uint64_t *)sp;

      // 1. 从 a7 读取系统调用号，从 a0~a5 读取参数
      // 2. 调用系统调用处理函数
      struct ret_info ret = syscall(regs[11], regs[4], regs[5], regs[6],
                                    regs[7], regs[8], regs[9]);
      // 3. 返回值写回栈上的 a0、a1，trap_s 恢复上下文时才会真正生效
      regs[4] = ret.a0;
      regs[5] = ret.a1;
      // 4. sepc += 4，跳过 ecall 指令；不 +4 会在返回后再次执行 ecall
      regs[16] += 4;
    }
    else {
      printf("Unknown exception! epc = 0x%016lx\n", epc);
      while (1);
    }
  }
  return;
}
