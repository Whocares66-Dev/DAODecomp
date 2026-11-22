#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "GFxConstShapeCharacterDef.h"

// The standalone resource header describes a different resource layout.
namespace StandaloneResource {
#include "GFxResource.h"
}

// Forwards to the embedded shape's virtual slot 16.
// FUNCTION: 0x00910940
void GFxConstShapeCharacterDef::f18()
{
    typedef void (__thiscall *ShapeMethod)(GFxConstShapeWithStyles*);
    ShapeMethod* methods = *reinterpret_cast<ShapeMethod**>(&shape);
    methods[16](&shape);
}
