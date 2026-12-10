#include <percpu.hh>
#include <sched/scheduler.hh>
#include <sched/task.hh>

namespace sched {
  extern "C" {
    [[gnu::section(".percpu")]] constinit scheduable $bootstrap_task{};
    [[gnu::section(".percpu")]] constinit scheduable* $current_task = nullptr;
  }

  scheduable* current() noexcept { return percpu_ptr(&$current_task).read(); }
} // namespace sched
