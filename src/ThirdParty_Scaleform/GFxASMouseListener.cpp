// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMouse.h"

namespace
{
struct GFxASMouseListenerConcrete : public GFxASMouseListener
{
    virtual void OnMouseMove(GASEnvironment *, UInt) const
    {
    }
    virtual void OnMouseDown(GASEnvironment *, UInt, UInt, GFxASCharacter *) const
    {
    }
    virtual void OnMouseUp(GASEnvironment *, UInt, UInt, GFxASCharacter *) const
    {
    }
    virtual void OnMouseWheel(GASEnvironment *, UInt, int, GFxASCharacter *) const
    {
    }
    virtual bool IsEmpty() const
    {
        return true;
    }
};
} // namespace

// From src/ThirdParty_Scaleform/0x009BF4E0_FUN_009BF4E0.cpp
// FUNCTION: 0x009BF4E0 GFxASMouseListener::`scalar deleting destructor'
GFxASMouseListener *EmitGFxASMouseListenerDeletingDtor()
{
    return new GFxASMouseListenerConcrete;
}

// From src/ThirdParty_Scaleform/0x009C02A0_FUN_009C02A0.cpp
// FUNCTION: 0x009C02A0 GASMouseCtorFunction::~GASMouseCtorFunction
struct GASMouseCtorFunctionEmit : public GASMouseCtorFunction
{
    virtual ~GASMouseCtorFunctionEmit();
};
GASMouseCtorFunctionEmit::~GASMouseCtorFunctionEmit()
{
}
