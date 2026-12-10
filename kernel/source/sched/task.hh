#ifndef _KERNEL_SCHED_TASK_HH
#define _KERNEL_SCHED_TASK_HH

#define SCHED_TASK_STATE_OFFSET      0
#define SCHED_TASK_IDENTIFIER_OFFSET 24
#define SCHED_TASK_CONTEXT_OFFSET    40
#define SCHED_TASK_RUNNING           1

#ifndef __ASM__

#  include <arch/stack.hh>
#  include <lib/list.hh>
#  include <sched/policy.hh>

namespace sched {
  template <typename derived> struct waitable_tag {
    static inline const char id = 0;
    static constexpr const void* type_id() noexcept { return &id; }
  };

  struct waiting_at {
    /// not waiting at anything
    constexpr waiting_at() noexcept = default;

    /// waiting at an object of type T
    template <typename T>
    constexpr waiting_at(T* ptr) noexcept
        : m_ptr(ptr), m_type_id(waitable_tag<T>::type_id()) {}

    /// are we waiting on something?
    explicit constexpr operator bool() const noexcept {
      return m_ptr != nullptr;
    }

    /// check downcast through a single pointer comparison
    template <typename T> T* as() const noexcept {
      return (m_type_id == waitable_tag<T>::type_id()) ? static_cast<T*>(m_ptr)
                                                       : nullptr;
    }

    /// are we waiting on an instance of T?
    template <typename T> bool is() const noexcept {
      return m_type_id == waitable_tag<T>::type_id();
    }

  private:
    void* m_ptr = nullptr;
    const void* m_type_id = nullptr;
  };

  enum class scheduable_state {
    Ready = 0,
    Running = 1,
    Blocked = 2,
    Zombie = 3,
  };

  struct scheduable {
    scheduable_state state = scheduable_state::Ready;
    waiting_at waiting_at = {};
    isize identifier = 0;
    policy_state policy = {};
    arch::stack context = {};
    lib::list::node<scheduable> active = {};

    constexpr order operator<=>(const scheduable& other) const noexcept {
      return this->policy <=> other.policy;
    }

    constexpr bool operator==(const scheduable& other) const noexcept {
      return (this->policy <=> other.policy) == order::equal;
    }
  };

  static_assert(tt::is_standard_layout<scheduable>(), "scheduable must be POD");
  static_assert(__builtin_offsetof(scheduable, identifier) ==
                SCHED_TASK_IDENTIFIER_OFFSET);
  static_assert(sizeof(scheduable::identifier) == sizeof(u64));
  static_assert(tt::is_trivially_copyable_v<scheduable>,
                "scheduable must be trivially copyable");
} // namespace sched

#endif /* __ASM__ */

#endif /* _KERNEL_SCHED_TASK_HH */
