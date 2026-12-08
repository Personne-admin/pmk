#ifndef _ARCH_X86_64_PERCPU_HH
#define _ARCH_X86_64_PERCPU_HH

namespace arch::percpu {
  template <typename T>
  concept scalar_access_impl =
      tt::is_trivially_copyable_v<T> &&
      (sizeof(T) == 1 || sizeof(T) == 2 || sizeof(T) == 4 || sizeof(T) == 8);

  template <scalar_access_impl T>
  [[gnu::always_inline]] inline T read(const T* sym) noexcept {
    if constexpr (sizeof(T) == 1) {
      u8 val;
      asm volatile("movb %%gs:%1, %0" : "=q"(val) : "m"(*sym));
      return __builtin_bit_cast(T, val);
    } else if constexpr (sizeof(T) == 2) {
      u16 val;
      asm volatile("movw %%gs:%1, %0" : "=r"(val) : "m"(*sym));
      return __builtin_bit_cast(T, val);
    } else if constexpr (sizeof(T) == 4) {
      u32 val;
      asm volatile("movl %%gs:%1, %0" : "=r"(val) : "m"(*sym));
      return __builtin_bit_cast(T, val);
    } else if constexpr (sizeof(T) == 8) {
      u64 val;
      asm volatile("movq %%gs:%1, %0" : "=r"(val) : "m"(*sym));
      return __builtin_bit_cast(T, val);
    }
  }

  template <scalar_access_impl T>
  [[gnu::always_inline]] inline void write(T* sym, T value) noexcept {
    if constexpr (sizeof(T) == 1) {
      u8 raw = __builtin_bit_cast(u8, value);
      asm volatile("movb %1, %%gs:%0" : "=m"(*sym) : "qi"(raw));
    } else if constexpr (sizeof(T) == 2) {
      u16 raw = __builtin_bit_cast(u16, value);
      asm volatile("movw %1, %%gs:%0" : "=m"(*sym) : "ri"(raw));
    } else if constexpr (sizeof(T) == 4) {
      u32 raw = __builtin_bit_cast(u32, value);
      asm volatile("movl %1, %%gs:%0" : "=m"(*sym) : "ri"(raw));
    } else if constexpr (sizeof(T) == 8) {
      u64 raw = __builtin_bit_cast(u64, value);
      asm volatile("movq %1, %%gs:%0" : "=m"(*sym) : "re"(raw));
    }
  }

  template <scalar_access_impl T>
  [[gnu::always_inline]] inline void add(T* sym, T delta) noexcept {
    if constexpr (sizeof(T) == 1) {
      asm volatile("addb %1, %%gs:%0" : "+m"(*sym) : "qi"(delta) : "cc");
    } else if constexpr (sizeof(T) == 2) {
      asm volatile("addw %1, %%gs:%0" : "+m"(*sym) : "ri"(delta) : "cc");
    } else if constexpr (sizeof(T) == 4) {
      asm volatile("addl %1, %%gs:%0" : "+m"(*sym) : "ri"(delta) : "cc");
    } else if constexpr (sizeof(T) == 8) {
      asm volatile("addq %1, %%gs:%0" : "+m"(*sym) : "re"(delta) : "cc");
    }
  }

  template <scalar_access_impl T>
  [[gnu::always_inline]] inline void sub(T* sym, T delta) noexcept {
    if constexpr (sizeof(T) == 1) {
      asm volatile("subb %1, %%gs:%0" : "+m"(*sym) : "qi"(delta) : "cc");
    } else if constexpr (sizeof(T) == 2) {
      asm volatile("subw %1, %%gs:%0" : "+m"(*sym) : "ri"(delta) : "cc");
    } else if constexpr (sizeof(T) == 4) {
      asm volatile("subl %1, %%gs:%0" : "+m"(*sym) : "ri"(delta) : "cc");
    } else if constexpr (sizeof(T) == 8) {
      asm volatile("subq %1, %%gs:%0" : "+m"(*sym) : "re"(delta) : "cc");
    }
  }
} // namespace arch::percpu

#endif /* _ARCH_X86_64_PERCPU_HH */
