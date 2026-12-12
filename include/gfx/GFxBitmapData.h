#ifndef INC_GFXBITMAPDATA_H
#define INC_GFXBITMAPDATA_H

#include "GFxAction.h"
#include "GFxCharacter.h"
#include "GFxObjectProto.h"

class GASBitmapData;
class GASBitmapDataProto;
class GASBitmapDataCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASBitmapData : public GASObject
{
    GPtr<GFxImageResource> pImageRes;

    void commonInit(GASEnvironment *penv);

  public:
    GASBitmapData(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
    }
    GASBitmapData(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }
    GASBitmapData(GASEnvironment *penv);

    ObjectType GetObjectType() const
    {
        return Object_BitmapData;
    }

    void SetImage(GASEnvironment *penv, GFxImageResource *pimg);
    GFxImageResource *GetImage() const
    {
        return pImageRes;
    }

    bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                   const GASPropFlags &flags = GASPropFlags());
    bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);

#ifdef LoadBitmap
#undef LoadBitmap
#endif
    static GASBitmapData *LoadBitmap(GASEnvironment *penv, const GFxString &linkageId);
    static GASBitmapData *LoadBitmap(GASEnvironment *penv, const GASString &linkageId); // 0x009A5920
};

// GFxEditTextCharacter::ProcessImageTags calls this entry at 0x009238E7.
GASBitmapData *LoadBitmapForImageTag(GASEnvironment *penv, const GFxString &linkageId); // 0x009A5C40

class GASBitmapDataProto : public GASPrototype<GASBitmapData>
{
  public:
    GASBitmapDataProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);
};

class GASBitmapDataCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

  public:
    GASBitmapDataCtorFunction(GASStringContext *psc);
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009A5DC0

    static void GlobalCtor(const GASFnCall &fn);
    static void LoadBitmap(const GASFnCall &fn);
};

#endif
