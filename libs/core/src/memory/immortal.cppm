module;

//! This module implememnts the [`Immortal`] type, which erases lifetimes by lowering the
//! class into a byte-buffer
//!
//! ## Warning
//! If the type was intended to destruct any time before program end then the storage acts
//! like a "leak" and never invokes the destructor. Usefull when you want to avoid certain
//! effects.

#include <array>
#include <concepts>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

export module gbox.core.memory:immortal;

import gbox.core.mixins;
import :policies;

export namespace immortal {

/// Holds a value of type `T` which outlives every scope it appears in
///
/// If a type has a lifetime, stifle it, effectively "leaking" the lifetime into static
/// memory.
template <typename T>
class Immortal final : public For<Immortal<T>, Where<memory::MoveOnly<Self>>> {
  private:
    class DirectImpl {
      public:
        template <typename... Args>
        explicit constexpr DirectImpl(Args &&...args)
            : value_(std::forward<Args>(args)...) {}

        T *get() { return &this->value_; }
        const T *get() const { return &this->value_; }

      private:
        T value_;
    };

    /// "Erases" the lifetime of some type which has a destructor, by placing it in a
    /// byte array and removing the class annotation until called upon via "get" or
    /// related
    class PlacementImpl {
      public:
        template <typename... Args>
        explicit PlacementImpl(Args &&...args) {
            ::new (static_cast<void *>(&this->space_)) T(std::forward<Args>(args)...);
        }

        T *get() { return std::launder(reinterpret_cast<T *>(&this->space_)); }

        const T *get() const {
            return std::launder(reinterpret_cast<const T *>(&this->space_));
        }

      private:
        alignas(T) std::array<unsigned char, sizeof(T)> space_;
    };

    /// Compile-time constructor factory type dependent on the context of construction
    using Storage = std::conditional_t<
        std::is_trivially_destructible_v<T>, DirectImpl, PlacementImpl>;

  public:
    /// Emplace constructor for the underlying type `T`
    template <typename... Args>
        requires std::constructible_from<T, Args...>
    explicit constexpr Immortal(Args &&...args) : impl_(std::forward<Args>(args)...) {}

    /// Constructs a value from the one another `Immortal` holds
    Immortal(Immortal &&other) noexcept(std::is_nothrow_move_constructible_v<T>)
        : impl_(std::move(*other)) {}

    /// Overwrites the held value with the one another `Immortal` holds
    Immortal &operator=(Immortal &&other) noexcept(std::is_nothrow_move_assignable_v<T>) {
        **this = std::move(*other);
        return *this;
    }

    /// Borrows the held value mutably
    T &operator*() { return *this->impl_.get(); }

    /// Borrows the held value
    const T &operator*() const { return *this->impl_.get(); }

    /// Reaches a member of the held value mutably
    T *operator->() { return this->impl_.get(); }

    /// Reaches a member of the held value
    const T *operator->() const { return this->impl_.get(); }

    /// Moves the held value out, handing it back to an ordinary automatic lifetime
    ///
    /// ## Safety
    /// The moved-from value left behind in storage is destroyed.
    T take() && {
        T value = std::move(**this);
        std::destroy_at(this->impl_.get());
        return value;
    }

  private:
    Storage impl_;
};

}  // namespace immortal
