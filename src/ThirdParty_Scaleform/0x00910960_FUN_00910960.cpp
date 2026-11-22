#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

#include "GFxConstShapeCharacterDef.h"

// The standalone resource header describes a shorter version of the base.
namespace StandaloneResource {
#include "GFxResource.h"
}

// Forwards to the embedded shape's virtual slot 18.
// FUNCTION: 0x00910960
void __fastcall FUN_00910960(GFxConstShapeCharacterDef* self, void*, int x)
{
    typedef void (__thiscall *ShapeMethod)(GFxConstShapeWithStyles*, int);
    GFxConstShapeWithStyles* shape = &self->shape;
    ShapeMethod* vtable = reinterpret_cast<ShapeMethod*>(shape->unk0);
    vtable[18](shape, x);
}
