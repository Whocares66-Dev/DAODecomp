// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"

class GFxASCharacter;

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>();

#include "gfx/GFxText.h"
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxAction.h"
// Emit the inline override without instantiating
// GASPrototype<GASTextFieldObject>.
#pragma inline_depth(0)

GASObjectInterface::ObjectType ForceEmit_GASTextFieldObject_GetObjectType(const GASTextFieldObject *object)
{
    return object->GASTextFieldObject::GetObjectType();
}

#pragma inline_depth()
// FUNCTION: 0x008CED90 GASTextFieldObject::GetObjectType

template <> __forceinline GWeakPtr<GFxASCharacter>::operator GPtr<GFxASCharacter>()
{
    CheckProxy();
    return GPtr<GFxASCharacter>(pObject);
}
