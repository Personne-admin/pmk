#ifndef _KERNEL_SCHED_POLICY_HH
#define _KERNEL_SCHED_POLICY_HH

#include <lib/list.hh>

namespace sched::detail {
  template <typename T>
  concept policy_impl =
      tt::is_standard_layout_v<T> && requires(const T& a, const T& b) {
        { a.compare(b) } noexcept -> tt::same_as<order>;
      };

  template <policy_impl policy> class policy_state : policy {
  protected:
    constexpr const policy& self() const noexcept {
      return static_cast<const policy&>(*this);
    }

  public:
    constexpr policy_state() noexcept = default;

    [[nodiscard]] constexpr order
    compare(const policy_state& other) const noexcept {
      return self().compare(other.self());
    }

    constexpr order operator<=>(const policy_state& other) const noexcept {
      return this->compare(other);
    }

    constexpr bool operator==(const policy_state& other) const noexcept {
      return (*this <=> other) == order::equal;
    }
  };
} // namespace sched::detail

#endif /* _KERNEL_SCHED_POLICY_HH */
