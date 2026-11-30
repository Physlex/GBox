module;

//! This module implements the [`Undefined`] type, a byte-buffer with room for a value of
//! type `T` which may or may not have been constructed yet.
//!
//! ## Warning
//! The storage keeps no record of whether it holds a value. Tracking that is the caller's
//! job, and every method that reads the value assumes the caller got it right.

#include <array>
#include <concepts>
#include <memory>
#include <new>
#include <utility>

export module gbox.core.memory:undefined;

import gbox.core.mixins;
import :policies;

export namespace undefined {

/// Holds room for exactly one `T`, without constructing it
///
/// The storage is never destroyed with a value inside it. A value placed with [`emplace`]
/// lives until [`take`] moves it back out.
///
/// # Example
/// ```cpp
/// auto slot = Undefined<Counter>();
/// slot.emplace(0);
/// slot.get()->tick();
/// auto counter = slot.take();
/// ```
template <typename T>
class Undefined final : public For<Undefined<T>, Where<memory::MoveOnly<Self>>> {
  public:
    /// Reserves the storage, leaving it empty
    Undefined() = default;

    /// Reserves the storage and constructs a value of type `T` inside it
    template <typename... Args>
        requires std::constructible_from<T, Args...>
    explicit Undefined(std::in_place_t /*tag*/, Args &&...args) {
        this->emplace(std::forward<Args>(args)...);
    }

    /// Constructs a value of type `T` in the storage, returning a reference to it
    ///
    /// ## Safety
    /// The storage must be empty. A value already inside is overwritten without being
    /// destroyed.
    template <typename... Args>
        requires std::constructible_from<T, Args...>
    T &emplace(Args &&...args) {
        return *::new (static_cast<void *>(&this->space_)) T(std::forward<Args>(args)...);
    }

    /// Reaches the held value mutably
    ///
    /// ## Safety
    /// The storage must hold a value.
    T *get() { return std::launder(reinterpret_cast<T *>(&this->space_)); }

    /// Reaches the held value
    ///
    /// ## Safety
    /// The storage must hold a value.
    const T *get() const {
        return std::launder(reinterpret_cast<const T *>(&this->space_));
    }

    /// Moves the held value out, leaving the storage empty
    ///
    /// ## Safety
    /// The storage must hold a value.
    T take()
        requires std::move_constructible<T>
    {
        T value = std::move(*this->get());
        std::destroy_at(this->get());
        return value;
    }

  private:
    alignas(T) std::array<unsigned char, sizeof(T)> space_;
};

}  // namespace undefined
