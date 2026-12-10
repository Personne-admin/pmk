#ifndef _KERNEL_SCHED_SCHEDULER_HH
#define _KERNEL_SCHED_SCHEDULER_HH

#include <sched/task.hh>

namespace sched {
  [[nodiscard]] scheduable* current() noexcept;
} // namespace sched

#endif /* _KERNEL_SCHED_SCHEDULER_HH */
