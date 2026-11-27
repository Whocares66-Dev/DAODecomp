// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSelection.h"
#include "gfx/GFxAsBroadcaster.h"

void FUN_009BE430(const GASFnCall& fn);

// FUNCTION: 0x009BE450
GASSelectionCtorFunction::GASSelectionCtorFunction(GASStringContext* context)
    : GASCFunctionObject(FUN_009BE430)
{
    GASStringContext* __restrict saved = context;
    GASObjectInterface* __restrict object = this;
    GASAsBroadcaster::Initialize(context, object);
    for (int i = 0; StaticFunctionTable[i].Name; ++i) {
        const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum |
                                 GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_ReadOnly);
        object->SetConstMemberRaw(saved, StaticFunctionTable[i].Name,
                                  GASValue(StaticFunctionTable[i].Function), flags);
    }
}
