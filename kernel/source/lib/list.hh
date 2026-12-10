#ifndef _KERNEL_LIB_LIST_HH
#define _KERNEL_LIB_LIST_HH

namespace lib::list {
  template <typename T> struct node {
    node* m_next = nullptr;
    node* m_prev = nullptr;

    template <typename cb> void iterate(cb&& fn) const {
      for (node* curr = m_next; curr != nullptr; curr = curr->m_next) {
        if constexpr (tt::predicate<cb, const T&>) {
          if (!fn(curr))
            break;
        } else if constexpr (tt::invocable<cb, const T&>) {
          fn(curr);
        } else {
          static_assert(
              tt::invocable<cb, const T&>,
              "Callback must accept (const T&) and return void or bool");
        }
      }
    }
  };
} // namespace lib::list

#endif /* _KERNEL_LIB_LIST_HH */
