#ifndef _KERNEL_LIB_TYPE_TRAITS_HH
#define _KERNEL_LIB_TYPE_TRAITS_HH

#ifndef __ASM__

namespace tt {
  template <class...> using void_t = void;

  template <class T> T&& declval() noexcept;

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

  template <class T> struct remove_cv {
    using type = T;
  };

  template <class T> struct remove_cv<const T> {
    using type = T;
  };

  template <class T> struct remove_cv<volatile T> {
    using type = T;
  };

  template <class T> struct remove_cv<const volatile T> {
    using type = T;
  };

  template <class T> using remove_cv_t = typename remove_cv<T>::type;

  template <class T> using remove_cvref_t = remove_cv_t<remove_reference_t<T>>;

  template <class T> struct is_lvalue_reference : false_type {};
  template <class T> struct is_lvalue_reference<T&> : true_type {};

  template <class T>
  inline constexpr bool is_lvalue_reference_v = is_lvalue_reference<T>::value;

  template <class T, class U> struct is_same : false_type {};
  template <class T> struct is_same<T, T> : true_type {};

  template <class T, class U>
  inline constexpr bool is_same_v = is_same<T, U>::value;

  namespace detail {
    template <class T, class U>
    concept same_helper = is_same_v<T, U>;
  }

  template <class T, class U>
  concept same_as = detail::same_helper<T, U> && detail::same_helper<U, T>;

  template <class T> constexpr T&& forward(remove_reference_t<T>& t) noexcept {
    return static_cast<T&&>(t);
  }

  template <class T> constexpr T&& forward(remove_reference_t<T>&& t) noexcept {
    static_assert(!is_lvalue_reference_v<T>,
                  "cannot forward an rvalue as an lvalue");
    return static_cast<T&&>(t);
  }

  template <class T>
  struct is_standard_layout : integral_constant<bool, __is_standard_layout(T)> {
  };

  template <class T>
  struct is_trivially_copyable
      : integral_constant<bool, __is_trivially_copyable(T)> {};

  template <class Base, class Derived>
  struct is_base_of : integral_constant<bool, __is_base_of(Base, Derived)> {};

  template <class T>
  inline constexpr bool is_standard_layout_v = __is_standard_layout(T);

  template <class T>
  inline constexpr bool is_trivially_copyable_v = __is_trivially_copyable(T);

  template <class Base, class Derived>
  inline constexpr bool is_base_of_v = __is_base_of(Base, Derived);

  template <class From, class To>
  concept convertible_to = __is_convertible_to(From, To) &&
                           requires { static_cast<To>(tt::declval<From>()); };

  template <bool Cond, class T = void> struct enable_if {};

  template <class T> struct enable_if<true, T> {
    using type = T;
  };

  template <bool Cond, class T = void>
  using enable_if_t = typename enable_if<Cond, T>::type;

  template <typename M> struct member_traits;

  template <typename C, typename N> struct member_traits<N C::*> {
    using owner = C;
    using node = N;
  };

  template <auto member> usize member_offset() {
    using owner = typename member_traits<decltype(member)>::owner;
    alignas(owner) static unsigned char storage[sizeof(owner)];
    const owner* obj = reinterpret_cast<const owner*>(storage);

    return reinterpret_cast<const unsigned char*>(&(obj->*member)) - storage;
  }

  template <auto member>
  typename member_traits<decltype(member)>::owner*
  container_of(typename member_traits<decltype(member)>::node* n) {
    using owner = typename member_traits<decltype(member)>::owner;

    return reinterpret_cast<owner*>(reinterpret_cast<unsigned char*>(n) -
                                    member_offset<member>());
  }

  template <class T> struct is_member_function_pointer : false_type {};
  template <class T, class C>
  struct is_member_function_pointer<T C::*>
      : integral_constant<bool, __is_function(T)> {};

  template <class T>
  inline constexpr bool is_member_function_pointer_v =
      is_member_function_pointer<remove_cv_t<T>>::value;

  template <class T> struct is_member_object_pointer : false_type {};
  template <class T, class C>
  struct is_member_object_pointer<T C::*>
      : integral_constant<bool, !__is_function(T)> {};

  template <class T>
  inline constexpr bool is_member_object_pointer_v =
      is_member_object_pointer<remove_cv_t<T>>::value;

  namespace detail {
    template <class C, class Pointed, class T1, class... Args>
    constexpr decltype(auto) invoke_memptr(Pointed C::* f, T1&& t1,
                                           Args&&... args) {
      if constexpr (__is_function(Pointed)) {
        if constexpr (is_base_of_v<C, remove_cvref_t<T1>>) {
          return (tt::forward<T1>(t1).*f)(tt::forward<Args>(args)...);
        } else {
          return ((*tt::forward<T1>(t1)).*f)(tt::forward<Args>(args)...);
        }
      } else {
        static_assert(sizeof...(args) == 0,
                      "Member data pointer cannot take arguments");

        if constexpr (is_base_of_v<C, remove_cvref_t<T1>>) {
          return tt::forward<T1>(t1).*f;
        } else {
          return (*tt::forward<T1>(t1)).*f;
        }
      }
    }
  } // namespace detail

  template <class F, class... Args>
  constexpr auto invoke(F&& f, Args&&... args)
      -> decltype(tt::forward<F>(f)(tt::forward<Args>(args)...)) {
    return tt::forward<F>(f)(tt::forward<Args>(args)...);
  }

  template <class M, class C, class T1, class... Args>
  constexpr auto invoke(M C::* f, T1&& t1, Args&&... args)
      -> decltype(detail::invoke_memptr(f, tt::forward<T1>(t1),
                                        tt::forward<Args>(args)...)) {
    return detail::invoke_memptr(f, tt::forward<T1>(t1),
                                 tt::forward<Args>(args)...);
  }

  namespace detail {
    template <class Void, class F, class... Args> struct invoke_result_impl {};

    template <class F, class... Args>
    struct invoke_result_impl<
        void_t<decltype(tt::invoke(tt::declval<F>(), tt::declval<Args>()...))>,
        F, Args...> {
      using type =
          decltype(tt::invoke(tt::declval<F>(), tt::declval<Args>()...));
    };
  } // namespace detail

  template <class F, class... Args>
  struct invoke_result : detail::invoke_result_impl<void, F, Args...> {};

  template <class F, class... Args>
  using invoke_result_t = typename invoke_result<F, Args...>::type;

  namespace detail {
    template <class B>
    concept boolean_testable = convertible_to<B, bool> && requires(B&& b) {
      { !tt::forward<B>(b) } -> convertible_to<bool>;
    };
  } // namespace detail

  template <class F, class... Args>
  concept invocable = requires(F&& fn, Args&&... args) {
    tt::invoke(tt::forward<F>(fn), tt::forward<Args>(args)...);
  };

  template <class F, class... Args>
  concept predicate = invocable<F, Args...> &&
                      detail::boolean_testable<invoke_result_t<F, Args...>>;
} // namespace tt

#endif /* __ASM__ */

#endif /* _KERNEL_LIB_TYPE_TRAITS_HH */
