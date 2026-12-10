#ifndef _KERNEL_SCHED_POLICY_SELECT_HH
#define _KERNEL_SCHED_POLICY_SELECT_HH

#include <sched/policy/common.hh>

#define _SCHED_POLICY_ROUND_ROBIN 1

#if _SCHED_POLICY == _SCHED_POLICY_ROUND_ROBIN
#  include <sched/policy/round_robin.hh>
#else
#  error "no scheduling policy selected"
#endif

namespace sched {
#if _SCHED_POLICY == _SCHED_POLICY_ROUND_ROBIN
  using policy_state = detail::policy_state<policy::round_robin::policy>;
#endif
} // namespace sched

#endif /* _KERNEL_SCHED_POLICY_SELECT_HH */
