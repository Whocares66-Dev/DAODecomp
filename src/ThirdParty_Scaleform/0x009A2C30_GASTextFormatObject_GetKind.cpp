#include "gfx/GFxTextFormat.h"

// Emits GASTextFormatObject::GetObjectType (returns Object_TextFormat = 0x1E, GASObjectInterface slot 2).
GASPrototype<GASTextFormatObject>* Emit_GASTextFormatObject(GASStringContext* psc, GASObject* pprototype)
{
    return new GASPrototype<GASTextFormatObject>(psc, pprototype);
}

// FUNCTION: 0x009A2C30 GASTextFormatObject::GetObjectType
