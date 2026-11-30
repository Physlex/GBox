//! This file implements unit testing for the static storage type

#include <gtest/gtest.h>

#include <probe.hpp>
#include <type_traits>
#include <utility>

import gbox.core;

// The storage carries no destructor of its own, whichever branch a type selects, so
// nothing containing it is registered to run at exit.
static_assert(std::is_trivially_destructible_v<memory::Immortal<Probe>>);
static_assert(std::is_trivially_destructible_v<memory::Immortal<int>>);

// Storage which is never destroyed may only ever name one value, so it is moved rather
// than copied.
static_assert(std::is_move_constructible_v<memory::Immortal<Probe>>);
static_assert(!std::is_copy_constructible_v<memory::Immortal<Probe>>);

namespace {

/// Identifies the value a test placed, so that reading one back names which it was
constexpr int PLACED_ID = 7;
constexpr int EXISTING_ID = 11;
constexpr int ABANDONED_ID = 5;

}  // namespace

/// Construct a `Immortal` from the arguments of its held type and read the value back
TEST(staticInPlace, staticTests) {
    auto held = memory::Immortal<Probe>(PLACED_ID);

    ASSERT_EQ(PLACED_ID, held->value);
}

/// Construct a `Immortal` from a value which was built beforehand
TEST(staticFromExistingValue, staticTests) {
    Probe::destroyed = 0;

    auto probe = Probe(EXISTING_ID);
    auto held = memory::Immortal<Probe>(std::move(probe));

    ASSERT_EQ(EXISTING_ID, held->value);
    ASSERT_EQ(0, Probe::destroyed);
}

/// Verify a `Immortal` leaving scope destroys nothing
TEST(staticNoDestructor, staticTests) {
    Probe::destroyed = 0;

    {
        auto held = memory::Immortal<Probe>(1);
        ASSERT_EQ(1, held->value);
    }

    ASSERT_EQ(0, Probe::destroyed);
}

/// Move a `Immortal` and verify the value arrives in the destination, destroying nothing
TEST(staticMove, staticTests) {
    Probe::destroyed = 0;

    auto held = memory::Immortal<Probe>(3);
    auto moved = std::move(held);

    ASSERT_EQ(3, moved->value);
    ASSERT_EQ(0, Probe::destroyed);
}

/// Verify the value a `Immortal` was moved out of is abandoned rather than destroyed
///
/// The source keeps its storage, since nothing is ever destroyed out of a `Immortal`, but
/// the value in it has given up ownership and no longer counts as live.
TEST(staticMoveAbandonsSource, staticTests) {
    Probe::destroyed = 0;

    {
        auto held = memory::Immortal<Probe>(ABANDONED_ID);
        auto moved = std::move(held);

        ASSERT_TRUE(moved->owner);
        // The source keeps its storage after a move, so reading it back is the assertion.
        // NOLINTNEXTLINE(bugprone-use-after-move,clang-analyzer-cplusplus.Move)
        ASSERT_FALSE(held->owner);
    }

    ASSERT_EQ(0, Probe::destroyed);
}

/// Overwrite the value a `Immortal` holds with the value of another
TEST(staticMoveAssign, staticTests) {
    Probe::destroyed = 0;

    auto held = memory::Immortal<Probe>(2);
    auto other = memory::Immortal<Probe>(4);

    held = std::move(other);

    ASSERT_EQ(4, held->value);
    ASSERT_EQ(0, Probe::destroyed);
}
