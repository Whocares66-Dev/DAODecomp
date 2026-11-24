#include "../../include/GFxFontManagerStates.h"

GFxFontManagerStates::GFxFontManagerStates() {}

// Returns a cached state, or delegates to the underlying state provider.
// FUNCTION: 0x0099E070 GFxFontManagerStates::GetStateAddRef
GFxState* GFxFontManagerStates::GetStateAddRef(GFxState::StateType type) const {
 if (type == 0x12) { GFxState* p = unk14; if (p) p->pRefCountImpl->pAddRef(p); return unk14; }
 if (type == 0x14) { GFxState* p = unk18; if (p) p->pRefCountImpl->pAddRef(p); return unk18; }
 if (type == 0x13) { GFxState* p = unk1C; if (p) p->pRefCountImpl->pAddRef(p); return unk1C; }
 if (type == 3) { GFxState* p = unk20; if (p) p->pRefCountImpl->pAddRef(p); return unk20; }
 return unk24->GetStateAddRef(type);
}

// FUNCTION: 0x0094DDF0 [thunk]:GFxFontManagerStates::`vector deleting destructor'
