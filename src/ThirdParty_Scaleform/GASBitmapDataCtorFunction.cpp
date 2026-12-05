// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBitmapData.h"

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

const GASNameFunction GASBitmapDataCtorFunction::StaticFunctionTable[] = {
    {"loadBitmap", &GASBitmapDataCtorFunction::LoadBitmap}, {0, 0}};
