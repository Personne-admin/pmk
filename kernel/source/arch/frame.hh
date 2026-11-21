#ifndef _KERNEL_ARCH_FRAME_HH
#define _KERNEL_ARCH_FRAME_HH

namespace arch {
  template <typename T>
  concept arch_trap_frame =
      tt::is_standard_layout_v<T> &&
      requires(T& mut_f, const T& const_f, uptr val, unsigned idx) {
        { const_f.arch_pc() } noexcept -> tt::same_as<uptr&>;
        { const_f.arch_sp() } noexcept -> tt::same_as<uptr&>;
      };

  template <typename arch_trapframe> class trap_frame : arch_trapframe {
  protected:
    constexpr trap_frame() noexcept = default;

    /// delayed evaluation until arch_trapframe is a concrete type
    ~trap_frame() noexcept {
      static_assert(arch_trap_frame<arch_trapframe>,
                    "Derived arch_trapframe is not an architecture trapframe!");
    }

    constexpr arch_trapframe& self() noexcept {
      return static_cast<arch_trapframe&>(*this);
    }
    constexpr const arch_trapframe& self() const noexcept {
      return static_cast<const arch_trapframe&>(*this);
    }

  public:
    [[nodiscard]] uptr& pc() noexcept { return self().arch_pc(); }
    [[nodiscard]] uptr& sp() noexcept { return self().arch_sp(); }
  };

#if _ARCH == _x86_64
#  include <arch/x86_64/frame.hh>
  using frame = trap_frame<arch::x86_64::trap_frame>;
#endif /* ARCH == x86_64 */

} // namespace arch

#endif /* _KERNEL_ARCH_FRAME_HH */
