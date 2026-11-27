// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontManager.h"

// Compares two font handle wrapper nodes by pointer identity, flags, and case-insensitive name.
// FUNCTION: 0x0099DEE0 GFxFontManager::NodePtr::operator==
class GFxFontManagerEmit : public GFxFontManager
{
public:
    typedef bool (NodePtr::*EqFn)(const NodePtr&) const;
    static EqFn GetEq() { return &NodePtr::operator==; }
};

void* ForceEmit()
{
    GFxFontManagerEmit::EqFn fn = GFxFontManagerEmit::GetEq();
    return *(void**)&fn;
}
