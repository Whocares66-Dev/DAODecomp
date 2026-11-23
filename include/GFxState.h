#ifndef DAO_GFX_STATE_H
#define DAO_GFX_STATE_H
#include "GRefCountBase.h"

class GFxState : public GRefCountBase<GFxState> {
public:
    int unk10;
    virtual ~GFxState() throw();
    GFxState(int stateType);
    // Retain base-only construction used by the vftable-emission probes.
    GFxState() throw() {}
};
#endif

// Scaleform units contain both out-of-line calls and non-throwing inlined
// state initialization. Opt in before including this header where required.
// Separate guards allow a later include to request an inline body safely.
#if defined(DAO_GFX_STATE_INLINE_CONSTRUCTOR) && !defined(DAO_GFX_STATE_CONSTRUCTOR_DEFINED)
#define DAO_GFX_STATE_CONSTRUCTOR_DEFINED
__forceinline GFxState::GFxState(int stateType) throw() : unk10(stateType) {
    SetRefCountMode(1);
}
#endif

#if defined(DAO_GFX_STATE_INLINE_DESTRUCTOR) && !defined(DAO_GFX_STATE_DESTRUCTOR_DEFINED)
#define DAO_GFX_STATE_DESTRUCTOR_DEFINED
inline GFxState::~GFxState() throw() {}
#endif

#undef DAO_GFX_STATE_INLINE_CONSTRUCTOR
#undef DAO_GFX_STATE_INLINE_DESTRUCTOR
