#ifndef _KERNEL_SCHED_POLICY_ROUND_ROBIN_HH
#define _KERNEL_SCHED_POLICY_ROUND_ROBIN_HH

#include <sched/policy/common.hh>

namespace sched::policy::round_robin {
  struct policy {
    usize enqueue_tick = 0;

    /// earlier enqueue runs first
    constexpr order compare(const policy& o) const noexcept {
      if (enqueue_tick < o.enqueue_tick)
        return order::less;

      if (enqueue_tick > o.enqueue_tick)
        return order::greater;

      return order::equal;
    }
  };
} // namespace sched::policy::round_robin

#endif /* _KERNEL_SCHED_POLICY_ROUND_ROBIN_HH */
