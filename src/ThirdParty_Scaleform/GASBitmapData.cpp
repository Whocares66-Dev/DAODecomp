// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxSoundObject.h"
#include <string.h>
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxMovieDef.h"
#pragma intrinsic(strcmp)

extern const GASNameFunction g_gasBitmapDataFunctionTable[];

// Emits GASBitmapData::GetObjectType (returns Object_BitmapData = 0x1A,
// GASObjectInterface slot 2).

// FUNCTION: 0x009A4EA0
bool GASBitmapData::SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                              const GASPropFlags &flags)
{
    const char *text = name.ToCStr();
    if (strcmp(text, "width") == 0 || strcmp(text, "height") == 0)
        return true;
    return GASObject::SetMember(env, name, value, flags);
}

// FUNCTION: 0x009A4F00
void GASBitmapData::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_BitmapData));
    SetMemberRaw(penv->GetSC(), penv->GetGC()->GetStringManager()->CreateConstString("width"),
                 GASValue(GASValue::UNSET), GASPropFlags(GASPropFlags::PropFlag_ReadOnly));
    SetMemberRaw(penv->GetSC(), penv->GetGC()->GetStringManager()->CreateConstString("height"),
                 GASValue(GASValue::UNSET), GASPropFlags(GASPropFlags::PropFlag_ReadOnly));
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

    GPtr<GASRectangleObject> prect(static_cast<GASRectangleObject *>(penv->OperatorNew(
                                       penv->GetGC()->FlashGeomPackage, penv->GetBuiltin(GASBuiltin_Rectangle))),
                                   GPtr<GASRectangleObject>::Adopt);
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
    GPtr<GASBitmapData> bitmap(new GASBitmapData(fn.Env), GPtr<GASBitmapData>::Adopt);
    fn.Result->SetAsObject(bitmap);
}

// FUNCTION: 0x009A53D0 GASPrototype<GASBitmapData,GASEnvironment>::GASPrototype

// FUNCTION: 0x009A54E0 GASPrototype<GASBitmapData,GASEnvironment>::DoesImplement

// FUNCTION: 0x009A5610
GASBitmapData *GASBitmapData::LoadBitmap(GASEnvironment *penv, const GFxString &linkageId)
{
    GASBitmapData *pobj = NULL;
    GPtr<GFxMovieDefImpl> pdefImpl = penv->GetTarget()->GetResourceMovieDef();
    if (pdefImpl)
    {
        const char *pidStr = linkageId.ToCStr();
        bool userImageProtocol = false;

        if (pidStr[0] == 'i' || pidStr[0] == 'I')
        {
            GFxString urlLowerCase = linkageId.ToLower();
            if (urlLowerCase.Substring(0, 6) == "img://")
                userImageProtocol = true;
            else if (urlLowerCase.Substring(0, 8) == "imgps://")
                userImageProtocol = true;
        }

        if (userImageProtocol)
        {
            GFxSharedState *pshared = penv->GetMovieRoot()->pSharedState.GetPtr();
            GPtr<GFxImageResource> pimageRes(
                GFxLoaderImpl::LoadMovieImage(pidStr, pshared->GetImageLoader(), pshared->GetLog()),
                GPtr<GFxImageResource>::Adopt);
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
            else
            {
                penv->LogScriptWarning("GASBitmapData::LoadBitmap: LoadMovieImageCallback failed "
                                       "to load image \"%s\"\n",
                                       pidStr);
            }
        }
        else
        {
            GFxResourceBindData rbd;
            bool failed;
            {
                GFxString key(linkageId.ToCStr());
                failed = !pdefImpl->GetExportedResource(&rbd, key);
            }
            if (failed)
                return NULL;
            if (rbd.pResource->GetResourceType() != GFxResource::RT_Image)
                return NULL;
            GFxImageResource *pimageRes = static_cast<GFxImageResource *>(rbd.pResource.GetPtr());
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
        }
    }
    return pobj;
}

// From src/ThirdParty_Scaleform/0x009A5920_FUN_009A5920.cpp
// FUNCTION: 0x009A5920
GASBitmapData *GASBitmapData::LoadBitmap(GASEnvironment *penv, const GASString &linkageId)
{
    GASBitmapData *pobj = 0;
    GPtr<GFxMovieDefImpl> pmd = penv->GetTarget()->GetResourceMovieDef();
    if (pmd)
    {
        const char *str = linkageId.ToCStr();
        bool isImage = false;
        if (*str == 'i' || *str == 'I')
        {
            GASString lurl = linkageId.ToLower();
            if (lurl.Substring(0, 6) == "img://")
                isImage = true;
            else if (lurl.Substring(0, 8) == "imgps://")
                isImage = true;
        }
        if (isImage)
        {
            GFxSharedState *pshared = penv->GetMovieRoot()->pSharedState;
            GPtr<GFxImageResource> pimageRes(
                GFxLoaderImpl::LoadMovieImage(str, pshared->GetImageLoader(), pshared->GetLog()),
                GPtr<GFxImageResource>::Adopt);
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
            else
            {
                penv->LogScriptWarning(
                    "GASBitmapData::LoadBitmap: LoadMovieImageCallback failed to load image \"%s\"\n", str);
            }
        }
        else
        {
            GFxResourceBindData resBindData;
            if (!pmd->GetExportedResource(&resBindData, linkageId.ToCStr()))
                return 0;
            if (resBindData.pResource->GetResourceType() != GFxResource::RT_Image)
                return 0;
            GFxImageResource *pimageRes = static_cast<GFxImageResource *>(resBindData.pResource.GetPtr());
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
        }
    }
    return pobj;
}

// FUNCTION: 0x009A5C40
GASBitmapData *LoadBitmapForImageTag(GASEnvironment *penv, const GFxString &linkageId)
{
    return GASBitmapData::LoadBitmap(penv, linkageId);
}

// FUNCTION: 0x009A5C50
GASBitmapDataProto::GASBitmapDataProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASBitmapData>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasBitmapDataFunctionTable, prototype);
}

const GASNameFunction GASBitmapDataCtorFunction::StaticFunctionTable[] = {
    {"loadBitmap", &GASBitmapDataCtorFunction::LoadBitmap}, {0, 0}};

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
        GPtr<GASBitmapData> bitmap(GASBitmapData::LoadBitmap(fn.Env, linkageId), GPtr<GASBitmapData>::Adopt);
        if (bitmap)
            fn.Result->SetAsObject(bitmap);
    }
}

// Compares two values and releases their string data.
// From src/ThirdParty_Scaleform/0x009A9B10_FUN_009A9B10.cpp

// FUNCTION: 0x009A5DC0
GASFunctionRef GASBitmapDataCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASBitmapDataCtorFunction(&sc));
    GPtr<GASObject> proto(new GASBitmapDataProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor),
                          GPtr<GASObject>::Adopt);
    gc->SetPrototype(GASBuiltin_BitmapData, proto);
    gc->FlashDisplayPackage->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_BitmapData), GASValue(ctor));
    return ctor;
}

// Builds a comma-separated font family list and applies it to each text format.

const GASNameFunction g_gasBitmapDataFunctionTable[] = {{"loadBitmap", &GASSoundProto::GetTransform}, {0, 0}};
