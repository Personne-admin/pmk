#ifndef __AUTOIMPORT_HH
#define __AUTOIMPORT_HH

#ifndef __ASM__

typedef unsigned int u8 __attribute__((mode(__QI__)));
typedef unsigned int u16 __attribute__((mode(__HI__)));
typedef unsigned int u32 __attribute__((mode(__SI__)));
typedef unsigned int u64 __attribute__((mode(__DI__)));

typedef signed int i8 __attribute__((mode(__QI__)));
typedef signed int i16 __attribute__((mode(__HI__)));
typedef signed int i32 __attribute__((mode(__SI__)));
typedef signed int i64 __attribute__((mode(__DI__)));

typedef unsigned int usize __attribute__((mode(__word__)));
typedef signed int isize __attribute__((mode(__word__)));

typedef unsigned int uptr __attribute__((mode(__pointer__)));
typedef signed int iptr __attribute__((mode(__pointer__)));

static_assert(sizeof(u8) == 1 && sizeof(i8) == 1, "8-bit types");
static_assert(sizeof(u16) == 2 && sizeof(i16) == 2, "16-bit types");
static_assert(sizeof(u32) == 4 && sizeof(i32) == 4, "32-bit types");
static_assert(sizeof(u64) == 8 && sizeof(i64) == 8, "64-bit types");
static_assert(sizeof(usize) == sizeof(void*) && sizeof(isize) == sizeof(void*),
              "usize/isize width");
static_assert(sizeof(uptr) == sizeof(void*) && sizeof(iptr) == sizeof(void*),
              "pointer-width types");

#  include <lib/type_traits.hh>

inline void* operator new(usize, void* p) throw() { return p; }
inline void* operator new[](usize, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {};
inline void operator delete[](void*, void*) throw() {};

template <class T, class... Args>
constexpr T* construct_at(T* p, Args&&... args) {
  return ::new (static_cast<void*>(p)) T(tt::forward<Args>(args)...);
}

/// result of comparing two comparibles
enum class order : signed char { less = -1, equal = 0, greater = 1 };

namespace detail {
  struct zero_literal {
    /// allow for default construction from int,
    /// for the literal 0, and only that
    consteval zero_literal(int v) noexcept {
      if (v != 0)
        __builtin_trap();
    }
  };
} // namespace detail

constexpr bool operator==(order o, detail::zero_literal) noexcept {
  return o == order::equal;
}
constexpr bool operator<(order o, detail::zero_literal) noexcept {
  return o == order::less;
}
constexpr bool operator<=(order o, detail::zero_literal) noexcept {
  return o != order::greater;
}
constexpr bool operator>(order o, detail::zero_literal) noexcept {
  return o == order::greater;
}
constexpr bool operator>=(order o, detail::zero_literal) noexcept {
  return o != order::less;
}

#endif /* __ASM__ */

#endif /* __AUTOIMPORT_HH */
