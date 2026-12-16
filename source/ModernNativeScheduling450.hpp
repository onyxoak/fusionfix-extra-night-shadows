#pragma once
#include <atomic>
// Startup-only diagnostic control for the authenticated modern backend. The
// native manager still receives every eligible light and both fallback plans.
namespace modern_native450 {
inline std::atomic<bool> requested{false};
inline bool Enabled() noexcept {return requested.load(std::memory_order_relaxed);}
}
