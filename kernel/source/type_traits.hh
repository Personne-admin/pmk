#ifndef _KERNEL_TYPE_TRAITS_HH
#define _KERNEL_TYPE_TRAITS_HH

#ifndef __ASM__

namespace tt {
  template <class T, T v> struct integral_constant {
    static constexpr T value = v;
    using value_type = T;
    using type = integral_constant;
    constexpr operator value_type() const noexcept { return value; }
    constexpr value_type operator()() const noexcept { return value; }
  };

  using true_type = integral_constant<bool, true>;
  using false_type = integral_constant<bool, false>;

  template <class T> struct remove_reference {
    using type = T;
  };

  template <class T> struct remove_reference<T&> {
    using type = T;
  };

  template <class T> struct remove_reference<T&&> {
    using type = T;
  };

  template <class T>
  using remove_reference_t = typename remove_reference<T>::type;

  template <class T> struct is_lvalue_reference : false_type {};
  template <class T> struct is_lvalue_reference<T&> : true_type {};

  template <class T>
  inline constexpr bool is_lvalue_reference_v = is_lvalue_reference<T>::value;

  template <class T> constexpr T&& forward(remove_reference_t<T>& t) noexcept {
    return static_cast<T&&>(t);
  }

  template <class T> constexpr T&& forward(remove_reference_t<T>&& t) noexcept {
    static_assert(!is_lvalue_reference_v<T>,
                  "cannot forward an rvalue as an lvalue");
    return static_cast<T&&>(t);
  }
} // namespace tt

#endif /* __ASM__ */

#endif /* _KERNEL_TYPE_TRAITS_HH */
