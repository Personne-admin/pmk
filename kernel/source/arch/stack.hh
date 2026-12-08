#ifndef _KERNEL_ARCH_STACK_HH
#define _KERNEL_ARCH_STACK_HH

namespace arch::detail {
  template <typename T>
  concept stack_impl =
      tt::is_standard_layout_v<T> && requires(T& mut_f, const T& const_f) {
        { const_f.arch_stack_base() } noexcept -> tt::same_as<uptr>;
        { mut_f.arch_stack_active() } noexcept -> tt::same_as<uptr&>;
      };

  template <stack_impl arch_stack> class stack : arch_stack {
  public:
    constexpr stack() noexcept = default;
    stack(uptr base, uptr entry, uptr arg) noexcept
        : arch_stack(base, entry, arg) {}

    [[nodiscard]] uptr stack_base() const noexcept {
      return self().arch_stack_base();
    }

    [[nodiscard]] uptr& stack_active() noexcept {
      return self().arch_stack_active();
    }

  private:
    constexpr arch_stack& self() noexcept {
      return static_cast<arch_stack&>(*this);
    }
    constexpr const arch_stack& self() const noexcept {
      return static_cast<const arch_stack&>(*this);
    }
  };

} // namespace arch::detail

#if _ARCH == _x86_64
#  include <arch/x86_64/stack.hh>
namespace arch {
  using stack = detail::stack<arch::x86_64::stack>;
} // namespace arch
#endif /* ARCH == x86_64 */

#endif /* _KERNEL_ARCH_STACK_HH */
