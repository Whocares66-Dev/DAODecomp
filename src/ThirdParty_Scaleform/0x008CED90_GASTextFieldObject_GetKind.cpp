#include "gfx/GFxText.h"

// Emits GASTextFieldObject::GetObjectType (returns Object_TextFieldASObject = 0xD, GASObjectInterface slot 2).
GASPrototype<GASTextFieldObject>* Emit_GASTextFieldObject(GASStringContext* psc, GASObject* pprototype)
{
    return new GASPrototype<GASTextFieldObject>(psc, pprototype);
}

// FUNCTION: 0x008CED90 GASTextFieldObject::GetObjectType
