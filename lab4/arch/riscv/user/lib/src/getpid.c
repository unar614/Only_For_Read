#include "getpid.h"
#include "syscall.h"
#include "types.h"

uint64_t current_sp() {
  register void *current_sp __asm__("sp");
  return (uint64_t)current_sp;
}
long getpid() {
  // 172 号系统调用，pid 由内核放在返回值的 a0 中
  struct ret_info ret = u_syscall(SYS_GETPID, 0, 0, 0, 0, 0, 0);
  long syscall_ret = (long)ret.a0;
  return syscall_ret;
}
