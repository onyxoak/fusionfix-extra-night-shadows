// OnyxOak modification project: Extra Night Shadows Fix and Better Headlights.
// Project direction, integration and visual testing by OnyxOak; Codex-assisted development.
// Modification notice: 2026-09-27. See ATTRIBUTION.md for upstream credits and GPL-3.0.
// Official release: https://www.nexusmods.com/gta4/mods/1459

#pragma once
#include <intrin.h>
#include <xmmintrin.h>

namespace fusionfix::shadows
{
    // The bundled x86 mid-hook preserves XMM registers but not x87/MXCSR.
    // Save legacy FP/SSE state, use masked round-to-nearest policy math, then
    // restore the game's complete incoming state before the native instruction.
    class FloatingPointState
    {
        alignas(16) unsigned char state_[512];
#if defined(_M_IX86)
        // FXRSTOR need not restore FIP/FDP/FOP on AMD CPUs when ES is clear.
        // The 32-bit legacy environment preserves those fields unconditionally,
        // including the full tag word; it contains no floating-point payloads.
        unsigned char environment_[28];
#endif
    public:
        FloatingPointState() noexcept
        {
            _fxsave(state_);
#if defined(_M_IX86)
            auto* environment = environment_;
            __asm {
                mov eax, environment
                fnstenv [eax]
            }
#endif
            _mm_setcsr(0x1F80);
#if defined(_M_IX86)
            __asm fninit
#endif
        }
        ~FloatingPointState() noexcept {
            _fxrstor(state_);
#if defined(_M_IX86)
            auto* environment = environment_;
            __asm {
                mov eax, environment
                // Do not deliver an incoming pending exception in this guard.
                // FLDENV below restores its original flags along with the mask.
                fnclex
                fldenv [eax]
            }
#endif
        }
        FloatingPointState(const FloatingPointState&) = delete;
        FloatingPointState& operator=(const FloatingPointState&) = delete;
    };
}
