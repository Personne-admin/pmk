#ifndef _KERNEL_PERCPU_HH
#define _KERNEL_PERCPU_HH

#include <arch/percpu.hh>

extern "C" uptr $percpu_delta;

template <typename Object> class percpu_ptr {
public:
  constexpr explicit percpu_ptr(Object* sym) noexcept : m_sym(sym) {}
  constexpr explicit percpu_ptr(Object& sym) noexcept : m_sym(&sym) {}

  [[gnu::always_inline]] Object read() const noexcept
    requires arch::percpu::scalar_access_impl<Object>
  {
    return arch::percpu::read(m_sym);
  }

  [[gnu::always_inline]] void write(Object value) const noexcept
    requires arch::percpu::scalar_access_impl<Object>
  {
    arch::percpu::write(m_sym, value);
  }

  [[gnu::always_inline]] void add(Object delta) const noexcept
    requires arch::percpu::scalar_access_impl<Object>
  {
    arch::percpu::add(m_sym, delta);
  }

  [[gnu::always_inline]] void sub(Object delta) const noexcept
    requires arch::percpu::scalar_access_impl<Object>
  {
    arch::percpu::sub(m_sym, delta);
  }

  template <auto Member> constexpr auto member() const noexcept {
    using owner = typename tt::member_traits<decltype(Member)>::owner;
    using field = typename tt::member_traits<decltype(Member)>::node;

    static_assert(tt::is_same_v<owner, Object>,
                  "member pointer does not belong to Object");

    return percpu_ptr<field>(&(m_sym->*Member));
  }

  [[gnu::always_inline]] Object* local_ptr() const noexcept {
    uptr delta = arch::percpu::read(&$percpu_delta);
    return reinterpret_cast<Object*>(reinterpret_cast<uptr>(m_sym) + delta);
  }

  constexpr Object* raw_sym() const noexcept { return m_sym; }

private:
  Object* m_sym;
};

template <typename Object> percpu_ptr(Object&) -> percpu_ptr<Object>;
template <typename Object> percpu_ptr(Object*) -> percpu_ptr<Object>;

#endif /* _KERNEL_PERCPU_HH */
