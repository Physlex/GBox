//! This file implements unit testing for the static reference type

#include <gtest/gtest.h>

#include <cstddef>
#include <type_traits>

import gbox.core;

using memory::Immortal;
using memory::StaticRef;

namespace {

/// Minimal type with a member to reach through a reference
struct Counter {
    int ticks = 0;

    void tick() { this->ticks += 1; }
};

}  // namespace

// A reference names a single holder of a static-lifetime value, passed on by move.
static_assert(std::is_move_constructible_v<StaticRef<Counter>>);
static_assert(!std::is_copy_constructible_v<StaticRef<Counter>>);

// A reference is only ever formed from storage that already holds a value, so there is no
// way to arrive at one which points at nothing.
static_assert(!std::is_default_constructible_v<StaticRef<Counter>>);
static_assert(!std::is_constructible_v<StaticRef<Counter>, std::nullptr_t>);
static_assert(!std::is_constructible_v<StaticRef<Counter>, Counter *>);

/// Reach the referenced value through the dereference operator
TEST(staticRefDeref, staticRefTests) {
    auto held = Immortal<Counter>();
    auto ref = StaticRef<Counter>::leak(std::move(held));

    (*ref).tick();

    ASSERT_EQ(1, (*ref).ticks);
}

/// Reach a member of the referenced value through the arrow operator
TEST(staticRefArrow, staticRefTests) {
    auto held = Immortal<Counter>();
    auto ref = StaticRef<Counter>::leak(std::move(held));

    ref->tick();
    ref->tick();

    ASSERT_EQ(2, ref->ticks);
}

/// Check that a static reference acts like a ptr when passed in as an abstract base class
/// of a given type
TEST(staticRefDerived, StaticRefTests) {
    class Base {
      public:
        virtual ~Base() = default;
        virtual bool is_base() { return true; }
    };

    class Derived final : public Base {
      public:
        bool is_base() override { return false; }
    };

    constexpr auto check_is_base = [](StaticRef<Base> base) -> bool {
        return base->is_base();
    };

    auto immortal_base = Immortal<Base>();
    auto static_ref_base = StaticRef<Base>::leak(std::move(immortal_base));
    ASSERT_TRUE(check_is_base(std::move(static_ref_base)));
}
