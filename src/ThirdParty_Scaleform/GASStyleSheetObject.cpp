// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetProto.h"

// Returns Object_StyleSheet (0x1F) for GASStyleSheetObject (GASObjectInterface
// slot 2).
// FUNCTION: 0x009AE0D0
GASObjectInterface::ObjectType GASStyleSheetObject::GetObjectType() const
{
    return Object_StyleSheet;
}
