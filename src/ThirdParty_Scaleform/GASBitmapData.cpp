// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxImageResource.h"
#include <string.h>

#pragma intrinsic(strcmp)

GASBitmapData *FUN_009A5610(GASEnvironment *penv, const GFxString &linkageId);

// Emits GASBitmapData::GetObjectType (returns Object_BitmapData = 0x1A,
// GASObjectInterface slot 2).
#pragma inline_depth(0)
GASObjectInterface::ObjectType ForceEmit_GASBitmapData_GetObjectType(const GASBitmapData *obj)
{
    return obj->GASBitmapData::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009A4EA0
bool GASBitmapData::SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                              const GASPropFlags &flags)
{
    const char *text = name.ToCStr();
    if (strcmp(text, "width") == 0 || strcmp(text, "height") == 0)
        return true;
    return GASObject::SetMember(env, name, value, flags);
}

// Binds an image resource to a GASBitmapData object and updates its read-only
// rectangle property.
// FUNCTION: 0x009A5020
void GASBitmapData::SetImage(GASEnvironment *penv, GFxImageResource *pimg)
{
    pImageRes = pimg;

    GASValue params[GFxRectangle_NumProperties];
    params[GFxRectangle_X] = GASValue(0);
    params[GFxRectangle_Y] = GASValue(0);
    params[GFxRectangle_Width] = GASValue((Float)pimg->GetWidth());
    params[GFxRectangle_Height] = GASValue((Float)pimg->GetHeight());

    GPtr<GASRectangleObject> prect = *static_cast<GASRectangleObject *>(
        penv->OperatorNew(penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Rectangle)));
    prect->SetProperties(penv->GetSC(), params);
    SetMemberRaw(penv->GetSC(), penv->GetGC()->GetStringManager()->CreateConstString("rectangle"), GASValue(prect),
                 GASPropFlags(GASPropFlags::PropFlag_ReadOnly));
}

// FUNCTION: 0x009A5210
bool GASBitmapData::GetMember(GASEnvironment *env, const GASString &name, GASValue *value)
{
    if (pImageRes)
    {
        const char *text = name.ToCStr();
        if (strcmp(text, "width") == 0)
        {
            value->SetNumber(GASNumber(pImageRes->GetWidth()));
            return true;
        }
        if (strcmp(text, "height") == 0)
        {
            value->SetNumber(GASNumber(pImageRes->GetHeight()));
            return true;
        }
    }
    return GASObject::GetMember(env, name, value);
}

// FUNCTION: 0x009A52D0 GASBitmapData::GetObjectType

// FUNCTION: 0x009A52F0 GASBitmapData::~GASBitmapData

// FUNCTION: 0x009A5350
GASBitmapData::GASBitmapData(GASEnvironment *env)
{
    commonInit(env);
}

// FUNCTION: 0x009A5380
void GASBitmapDataCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    GPtr<GASBitmapData> bitmap = *new GASBitmapData(fn.Env);
    fn.Result->SetAsObject(bitmap);
}

// FUNCTION: 0x009A5C40
GASBitmapData *GASBitmapData::LoadBitmap(GASEnvironment *penv, const GFxString &linkageId)
{
    return FUN_009A5610(penv, linkageId);
}
