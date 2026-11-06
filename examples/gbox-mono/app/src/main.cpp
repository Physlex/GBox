/** @file `examples/gbox-mono/app/src/main.cpp`
 *  @brief This file demonstrates consuming gbox as a package from a downstream project.
 *
 *  The two `import` declarations are what this example exists to prove. Neither module is
 *  built here: both are compiled from interface units the gbox package installed, reached
 *  through `find_package(gbox)`.
 */

#include <stdint.h>
#include <stdio.h>

#include <cstddef>
#include <utility>

import gbox.core;
import gbox.cell;
import gbox.funky;
import gbox.runtime;

using cell::StaticCell;
using fn::Thunk;
using result::Err;
using result::Ok;
using result::Result;
using runtime::Executor;

/// Error cases for the demonstration below.
enum class Error : uint8_t {
    /// Doubling was asked for on a value that cannot be doubled.
    Negative
};

/// Doubles a value, or reports why it could not.
static Result<int32_t, Error> doubled(int32_t value) {
    if (value < 0) {
        return Err(Error::Negative);
    }

    return Ok(value * 2);
}

/// This should really be something that can be automatically "reinterpreted"
/// and type-specified
[[clang::annotate("task")]]
static inline void hello_msg(const char *msg) {
    printf("Hello, world! Message: %s\n", msg);
}

int32_t main(int32_t argc, char **argv) {
    auto valid = doubled(21);
    auto erroneous = doubled(-1);

    printf("doubled: %d\n", std::move(valid).assume_ok());
    printf("negative is erroneous: %s\n", erroneous.is_err() ? "yes" : "no");

    // TODO: Tasks reach the executor directly until the runtime grows a channel.
    constexpr std::size_t MAX_TASKS = 8;
    Executor<MAX_TASKS> kernel;

    auto first = [] { hello_msg("420"); };
    using First = Thunk<decltype(first), void>;

    auto first_ref = StaticCell<First>::make().init(First(first));
    if (first_ref.is_err()) {
        printf("ERROR: Task 0 failed to settle\n");
        return 1;
    }

    if (kernel.enqueue(std::move(first_ref).assume_ok()).is_err()) {
        printf("ERROR: Task 0 failed to enqueue\n");
        return 1;
    }

    auto second = [] { hello_msg("67"); };
    using Second = Thunk<decltype(second), void>;

    auto second_ref = StaticCell<Second>::make().init(Second(second));
    if (second_ref.is_err()) {
        printf("ERROR: Task 1 failed to settle\n");
        return 1;
    }

    if (kernel.enqueue(std::move(second_ref).assume_ok()).is_err()) {
        printf("ERROR: Task 1 failed to enqueue\n");
        return 1;
    }

    kernel.run_to_completion();

    return 0;
}
