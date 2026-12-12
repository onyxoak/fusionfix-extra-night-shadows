#pragma once
#include <cstdint>
namespace modern_source410 {
// Additional world sources originally requested a per-frame map only. Modern
// FusionFix separately caches static geometry and overlays moving casters.
// Callers use their existing fresh producer or queued validators.414 publishes
// this request at the first native-visible source copy; queued validation can
// still withdraw it. A rejected private packet loses both added shadow flags.
constexpr uint32_t Flags(uint32_t flags,bool modern,bool model,bool signal) noexcept {
 if(!modern||(!model&&!signal))return flags;
 return flags&4u?flags|2u:flags&~2u;
}
}
