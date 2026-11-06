export module gbox.core.memory;

export import :policies;
export import :immortal;
export import :static_ref;
export import :undefined;

export namespace memory {

using immortal::Immortal;
using static_ref::StaticRef;
using undefined::Undefined;

}  // namespace memory
