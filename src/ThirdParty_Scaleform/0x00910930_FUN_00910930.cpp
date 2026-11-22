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

// Forwards a call to virtual slot 2 of the subobject at offset 0x10.
// FUNCTION: 0x00910930
void __fastcall FUN_00910930(GFxConstShapeCharacterDef* self, void*, int x)
{
    typedef void (__thiscall *ShapeMethod)(GFxConstShapeWithStyles*, int);
    GFxConstShapeWithStyles* shape = &self->shape;
    ShapeMethod* methods = *reinterpret_cast<ShapeMethod**>(shape);
    methods[2](shape, x);
}
