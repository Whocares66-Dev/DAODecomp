// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxSoundObject.h"
#include <string.h>

#pragma intrinsic(strcmp)

extern const GASNameFunction g_gasBitmapDataFunctionTable[];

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

// FUNCTION: 0x009A54E0 GASPrototype<GASBitmapData,GASEnvironment>::DoesImplement

// FUNCTION: 0x009A5C40
GASBitmapData *FUN_009A5C40(GASEnvironment *penv, const GFxString &linkageId)
{
    return GASBitmapData::LoadBitmap(penv, linkageId);
}

// FUNCTION: 0x009A5C50
GASBitmapDataProto::GASBitmapDataProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASBitmapData>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasBitmapDataFunctionTable, prototype);
}

// FUNCTION: 0x009A5C90
GASBitmapDataCtorFunction::GASBitmapDataCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    GASStringContext *__restrict saved = context;
    GASObjectInterface *__restrict object = this;
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_DontEnum);
        object->SetConstMemberRaw(saved, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
    }
}

// BitmapData.loadBitmap(linkageId): null, or the bitmap the linkage id names.
// FUNCTION: 0x009A5D40
void GASBitmapDataCtorFunction::LoadBitmap(const GASFnCall &fn)
{
    fn.Result->SetNull();
    if (fn.NArgs >= 1)
    {
        GASString linkageId(fn.Arg(0).ToString(fn.Env));
        GPtr<GASBitmapData> bitmap = *GASBitmapData::LoadBitmap(fn.Env, linkageId);
        if (bitmap)
            fn.Result->SetAsObject(bitmap);
    }
}

// FUNCTION: 0x009A5DC0
GASFunctionRef GASBitmapDataCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASBitmapDataCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASBitmapDataProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_BitmapData, proto);
    gc->FlashDisplayPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_BitmapData), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009B9590 GASPrototype<GASBitmapData>::GetMemberRaw

const GASNameFunction g_gasBitmapDataFunctionTable[] = {{"loadBitmap", &GASSoundProto::GetTransform}, {0, 0}};

const GASNameFunction GASBitmapDataCtorFunction::StaticFunctionTable[] = {
    {"loadBitmap", &GASBitmapDataCtorFunction::LoadBitmap}, {0, 0}};
