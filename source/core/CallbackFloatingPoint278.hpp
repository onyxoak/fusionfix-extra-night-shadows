#pragma once
#include <intrin.h>

namespace fusionfix::shadows {
// Transparent callback guard: unlike policy-math FloatingPointState, leave
// incoming rounding, exception masks, stack and MXCSR in effect in the callback.
// FXRSTOR alone can leave the last x87 instruction/data pointers on AMD when
// ES is clear. FLDENV restores the complete legacy environment unconditionally.
class CallbackFloatingPoint278 {
    alignas(16) unsigned char state_[512];
#if defined(_M_IX86)
    unsigned char environment_[28];
#endif
public:
    CallbackFloatingPoint278() noexcept {
        _fxsave(state_);
#if defined(_M_IX86)
        auto* environment = environment_;
        __asm {
            mov eax, environment
            fnstenv [eax]
            // FNSTENV masks exceptions; restore them before calling anything.
            fldenv [eax]
        }
#endif
    }
    ~CallbackFloatingPoint278() noexcept {
        _fxrstor(state_);
#if defined(_M_IX86)
        auto* environment = environment_;
        __asm {
            mov eax, environment
            // FXRSTOR can reinstate a pending unmasked exception. FLDENV is
            // a waiting instruction; clear that transient status first, then
            // reload the original flags/masks/pointers together below.
            fnclex
            fldenv [eax]
        }
#endif
    }
    CallbackFloatingPoint278(const CallbackFloatingPoint278&) = delete;
    CallbackFloatingPoint278& operator=(const CallbackFloatingPoint278&) = delete;
};
}
