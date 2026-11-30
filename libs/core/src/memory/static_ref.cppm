module;

//! This module implements the `StaticRef` type, which acts like a static lifetime
//! reference

#include <type_traits>
#include <utility>

export module gbox.core.memory:static_ref;

import gbox.core.mixins;
import :immortal;
import :policies;

using immortal::Immortal;

export namespace static_ref {

/// Points at a value which is never destroyed.
///
/// # Example
/// ```cpp
/// auto counter = Immortal<Counter>(0);
/// auto ref = StaticRef<Counter>(counter);
/// ref->tick();
/// ```
template <typename T>
class StaticRef final : public For<StaticRef<T>, Where<memory::MoveOnly<Self>>> {
  public:
    /// Explicitly leak an outer value without checking it's lifetime
    ///
    /// Converts the associated type `U` into an `Immortal<U>`, denoting that the type's
    /// deconstructor will never be invoked
    static StaticRef leak(Immortal<T> &&value) { return StaticRef(&*std::move(value)); }

    /// Construct a static reference of type `U`, ensuring that the underlying type is
    /// static in lifetime duration
    template <Immortal<T> &U>
    static StaticRef from_ref() {
        return StaticRef(&*U);
    }

    /// Pointer dereferencing operator
    ///
    /// Used in place of `(*class_name).do_something()`
    ///
    /// ## Example
    /// ```C++
    /// class Type {
    ///     void do_something() {
    ///         printf("Howdy!\n");
    ///     }
    /// };
    ///
    /// auto foo(StaticRef<Type> value) {
    ///     value->do_something(); // invoked like a pointer would be
    /// }
    /// ```
    T *operator->() const { return this->value_; }

    /// Dereferncing operator overload retrieving the inner value
    T &operator*() const { return *this->value_; }

    /// Auto constructor for base class derivable behaviour
    ///
    /// ## Usage
    /// ```C++
    /// class Base {
    ///   public:
    ///     virtual bool foo() {
    ///       return true;
    ///     }
    /// }
    ///
    /// class Derived final: public Base {
    ///   public:
    ///     bool foo() override {
    ///         return false;
    ///     }
    /// }
    ///
    /// void bar(StaticRef<Base> base_value) {
    ///     base_value->foo(); // returns true, always
    /// }
    ///
    /// void baz(StaticRef<Derived> derived_value) {
    ///     bar(derived_value); // automatically converted to base class
    /// }
    /// ```
    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U *, T *>>>
    StaticRef(StaticRef<U> &&other) : value_(&*std::move(other)) {}

  private:
    StaticRef(T *ptr) : value_(ptr) {}

    T *value_;
};

}  // namespace static_ref
