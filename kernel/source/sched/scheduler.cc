#include <sched/task.hh>

namespace sched {
  extern "C" {
    [[gnu::section(".percpu")]] constinit scheduable $bootstrap_task{};
    [[gnu::section(".percpu")]] constinit scheduable* $current_task = nullptr;
  }
} // namespace sched
