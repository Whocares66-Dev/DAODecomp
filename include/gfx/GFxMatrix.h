#ifndef INC_GFXMATRIX_H
#define INC_GFXMATRIX_H

#include "GRefCount.h"
#include "GFxCharacter.h"
#include "GFxObject.h"
#include "GFxObjectProto.h"

const Float GASGradientBoxMagicNumber = 1.0f / 1638.4f;

#ifndef GFC_NO_FXPLAYER_AS_MATRIX

class GASMatrixObject;
class GASMatrixProto;

class GASValue;

class GASMatrixObject : public GASObject
{
    friend class GASMatrixProto;

  protected:
    GASMatrixObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
    }
    GASMatrixObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    typedef GASValue GASMatrixArray[6];

    GASMatrixObject(GASEnvironment *penv); // 0x009C60B0

    virtual ObjectType GetObjectType() const
    {
        return Object_Matrix;
    }

    GASMatrixArray *GetMatrixAsValuesArray(GASStringContext *psc, GASMatrixArray *marr);

    GMatrix2D GetMatrix(GASEnvironment *env);
    void SetMatrix(GASEnvironment *env, const GMatrix2D &m);

    void SetMatrixTwips(GASStringContext *psc, const GMatrix2D &m);
};

class GASMatrixProto : public GASPrototype<GASMatrixObject>
{
  public:
    GASMatrixProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static void ToString(const GASFnCall &fn);
    static void Clone(const GASFnCall &fn);
    static void Concat(const GASFnCall &fn);
    static void CreateBox(const GASFnCall &fn);
    static void CreateGradientBox(const GASFnCall &fn);
    static void DeltaTransformPoint(const GASFnCall &fn);
    static void Identity(const GASFnCall &fn);
    static void Invert(const GASFnCall &fn);
    static void Rotate(const GASFnCall &fn);
    static void Scale(const GASFnCall &fn);
    static void TransformPoint(const GASFnCall &fn);
    static void Translate(const GASFnCall &fn);
};

#endif

#endif
