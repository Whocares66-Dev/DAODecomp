// FLAGS: /O2 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASKeyAsObject.h"

// Instantiate the delegate's inline virtual methods for byte comparison.
namespace
{
struct KeyListenerEmitter : GASKeyAsObject
{
    template <class Owner> static GFxKeyboardState::IListener *Create(Owner *owner)
    {
        return new KeyListener(owner);
    }
};

template GFxKeyboardState::IListener *KeyListenerEmitter::Create(GASKeyAsObject *);
} // namespace

// FUNCTION: 0x009341E0 GASKeyAsObject::KeyListener::Update
// FUNCTION: 0x00938FB0 GASKeyAsObject::KeyListener::OnKeyDown
// FUNCTION: 0x00938FE0 GASKeyAsObject::KeyListener::OnKeyUp
