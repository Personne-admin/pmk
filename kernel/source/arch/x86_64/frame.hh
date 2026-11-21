#ifndef _KERNEL_ARCH_X86_64_FRAME_HH
#define _KERNEL_ARCH_X86_64_FRAME_HH

namespace arch::x86_64 {
  struct trap_frame {
    uptr r15, r14, r13, r12, r11, r10, r9, r8, rbp, rdi, rsi, rdx, rcx, rbx,
        rax, vector, error_code, rip, cs, rflags, rsp, ss, handler_rip,
        handler_rsp;

  public:
    [[nodiscard]] uptr& arch_pc() noexcept { return rip; }
    [[nodiscard]] uptr& arch_sp() noexcept { return rsp; }
  };
} // namespace arch::x86_64

#endif /* _KERNEL_ARCH_X86_64_FRAME_HH */
