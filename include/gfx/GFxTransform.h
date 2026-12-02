#ifndef INC_GFXTRANSFORM_H
#define INC_GFXTRANSFORM_H

#include "GRefCount.h"
#include "GFxCharacter.h"
#include "GFxObject.h"
#include "GFxPlayerImpl.h"
#include "GFxMatrix.h"
#include "GFxColorTransform.h"
#include "GFxRectangle.h"
#include "GFxObjectProto.h"

#ifndef GFC_NO_FXPLAYER_AS_TRANSFORM

class GASTransformObject;
class GASTransformProto;
class GASEnvironment;

class GASTransformObject : public GASObject
{
    friend class GASTransformProto;
    GWeakPtr<GFxMovieRoot> MovieRoot;
    GPtr<GFxCharacterHandle> TargetHandle;
    void FUN_009C3870(GFxASCharacter *character); // 0x009C3870

#ifndef GFC_NO_FXPLAYER_AS_MATRIX
    GPtr<GASMatrixObject> Matrix;
#endif

#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM
    GPtr<GASColorTransformObject> ColorTransform;
#endif

#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
    GPtr<GASRectangleObject> PixelBounds;
#endif

  protected:
    GASTransformObject(GASStringContext *scArg)
    {
        GUNUSED(scArg);
    }
    GASTransformObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASTransformObject(GASEnvironment *penv, GFxASCharacter *pcharacter); // 0x009C4250

    virtual ObjectType GetObjectType() const
    {
        return Object_Transform;
    }

    virtual bool GetMember(GASEnvironment *penv, const GASString &name,
                           GASValue *val); // 0x009C3B60
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());
};

class GASTransformProto : public GASPrototype<GASTransformObject>
{
  public:
    GASTransformProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static const GASNameFunction FunctionTable[];
};

#endif
#endif
