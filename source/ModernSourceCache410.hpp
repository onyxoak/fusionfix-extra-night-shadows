#pragma once
#include <cstdint>
namespace modern_source410 {
// Additional world sources originally requested a per-frame map only. Modern
// FusionFix separately caches static geometry and overlays moving casters.
// Authority comes from the existing fresh queued validators immediately before
// this operation. A rejected private packet loses both of our shadow flags.
constexpr uint32_t Flags(uint32_t flags,bool modern,bool model,bool signal) noexcept {
 if(!modern||(!model&&!signal))return flags;
 return flags&4u?flags|2u:flags&~2u;
}
}
