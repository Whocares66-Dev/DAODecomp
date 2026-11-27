// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxImageResource.h"

// Emits GASBitmapData::GetObjectType (returns Object_BitmapData = 0x1A, GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASBitmapData_GetObjectType(const GASBitmapData* obj)
{
    return obj->GASBitmapData::GetObjectType();
}
#pragma inline_depth()

// Binds an image resource to a GASBitmapData object and updates its read-only rectangle property.
// FUNCTION: 0x009A5020
void GASBitmapData::SetImage(GASEnvironment* penv, GFxImageResource* pimg)
{
    pImageRes = pimg;

    GASValue params[GFxRectangle_NumProperties];
    params[GFxRectangle_X] = GASValue(0);
    params[GFxRectangle_Y] = GASValue(0);
    params[GFxRectangle_Width] = GASValue((Float)pimg->GetWidth());
    params[GFxRectangle_Height] = GASValue((Float)pimg->GetHeight());

    GPtr<GASRectangleObject> prect = *static_cast<GASRectangleObject*>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Rectangle)));
    prect->SetProperties(penv->GetSC(), params);
    SetMemberRaw(penv->GetSC(), penv->GetGC()->GetStringManager()->CreateConstString("rectangle"), GASValue(prect), GASPropFlags(GASPropFlags::PropFlag_ReadOnly));
}

// FUNCTION: 0x009A52D0 GASBitmapData::GetObjectType
