#ifndef INC_GFXCOLORTRANSFORM_H
#define INC_GFXCOLORTRANSFORM_H

#include "GFxObject.h"
#include "GFxObjectProto.h"

#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM

class GASColorTransformObject;
class GASColorTransformProto;

class GASValue;

typedef GRenderer::Cxform GASColorTransform;

enum GFxColorTransform_Property
{
    GFxColorTransform_RedMultiplier,
    GFxColorTransform_GreenMultiplier,
    GFxColorTransform_BlueMultiplier,
    GFxColorTransform_AlphaMultiplier,
    GFxColorTransform_RedOffset,
    GFxColorTransform_GreenOffset,
    GFxColorTransform_BlueOffset,
    GFxColorTransform_AlphaOffset,
    GFxColorTransform_NumProperties
};

class GASColorTransformObject : public GASObject
{
    GASColorTransform ColorTransform;
    friend class GASColorTransformProto;

  protected:
    GASColorTransformObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
    }
    GASColorTransformObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASColorTransformObject(GASEnvironment *penv);

    virtual ObjectType GetObjectType() const
    {
        return Object_ColorTransform;
    }

    GASColorTransform *GetColorTransform()
    {
        return &ColorTransform;
    }
    void SetColorTransform(const GASColorTransform &ctArg)
    {
        ColorTransform = ctArg;
    }

    void GetProperties(GASStringContext *psc, GASValue params[GFxColorTransform_NumProperties]);
    void SetProperties(GASStringContext *psc, const GASValue params[GFxColorTransform_NumProperties]);

    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());
};

class GASColorTransformProto : public GASPrototype<GASColorTransformObject>
{
  public:
    GASColorTransformProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static const GASNameFunction FunctionTable[];

    static void Concat(const GASFnCall &fn);
    static void ToString(const GASFnCall &fn);
};

void GFxObject_GetColorTransformProperties(GASEnvironment *penv, GASObject *pobj,
                                           GASValue params[GFxColorTransform_NumProperties]);

#endif
#endif
