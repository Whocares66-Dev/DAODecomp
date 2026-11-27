// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxObjectProto.h"

// FUNCTION: 0x00939C30
GASSuperObject::GASSuperObject(GASObject* superProtoArg, GASObjectInterface* _thisArg, const GASFunctionRef& ctorArg) :
    SuperProto(superProtoArg), RealThis(_thisArg), Constructor(ctorArg)
{
    pProto = superProtoArg;
}
