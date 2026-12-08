#ifndef _KERNEL_ARCH_X86_64_STACK_HH
#define _KERNEL_ARCH_X86_64_STACK_HH

namespace arch::x86_64 {
  struct context_frame {
    u64 r15;
    u64 r14;
    u64 r13;
    u64 r12;
    u64 rbx;
    u64 rbp;
    u64 rip;
  };

  extern "C" void thread_trampoline();

  class stack {
  public:
    constexpr stack() noexcept = default;
    stack(uptr base, uptr entry, uptr arg) noexcept : m_base(base) {
      uptr aligned_top = base & ~static_cast<uptr>(0xF);
      this->write_stack_prologue(aligned_top, entry, arg);
    }

    [[nodiscard]] uptr arch_stack_base() const noexcept { return m_base; }
    [[nodiscard]] uptr& arch_stack_active() noexcept { return m_active; }

  private:
    uptr m_active = 0, m_base = 0;

    void write_stack_prologue(uptr top, uptr entry, uptr arg) noexcept {
      top -= sizeof(context_frame);
      auto* frame = reinterpret_cast<context_frame*>(top);

      frame->r15 = 0;
      frame->r14 = 0;
      frame->r13 = arg;
      frame->r12 = entry;
      frame->rbx = 0;
      frame->rbp = 0;
      frame->rip = reinterpret_cast<u64>(&thread_trampoline);

      m_active = top;
    }
  };

  static_assert(tt::is_standard_layout<stack>(), "stack must be POD");
  static_assert(tt::is_standard_layout<context_frame>(),
                "context_frame must be POD");
} // namespace arch::x86_64

#endif /* _KERNEL_ARCH_X86_64_STACK_HH */
