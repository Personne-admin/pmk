#ifndef _KERNEL_ARCH_FRAME_HH
#define _KERNEL_ARCH_FRAME_HH

namespace arch::detail {
  template <typename T>
  concept arch_trap_frame_impl =
      tt::is_standard_layout_v<T> && requires(T& mut_f) {
        { mut_f.arch_pc() } noexcept -> tt::same_as<uptr&>;
        { mut_f.arch_sp() } noexcept -> tt::same_as<uptr&>;
      };

  template <arch_trap_frame_impl arch_trap_frame>
  class trap_frame : arch_trap_frame {
  protected:
    constexpr trap_frame() noexcept = default;

    constexpr arch_trap_frame& self() noexcept {
      return static_cast<arch_trap_frame&>(*this);
    }
    constexpr const arch_trap_frame& self() const noexcept {
      return static_cast<const arch_trap_frame&>(*this);
    }

  public:
    [[nodiscard]] uptr& pc() noexcept { return self().arch_pc(); }
    [[nodiscard]] uptr& sp() noexcept { return self().arch_sp(); }
  };
} // namespace arch::detail

#if _ARCH == _x86_64
#  include <arch/x86_64/frame.hh>
namespace arch {
  using trap_frame = detail::trap_frame<arch::x86_64::trap_frame>;
} // namespace arch
#endif /* ARCH == x86_64 */

#endif /* _KERNEL_ARCH_FRAME_HH */
