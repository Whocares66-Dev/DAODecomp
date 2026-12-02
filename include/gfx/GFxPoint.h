#ifndef INC_GFXPOINT_H
#define INC_GFXPOINT_H

#ifndef GFC_NO_FXPLAYER_AS_POINT

#include "GFxObject.h"
#include "GFxObjectProto.h"

class GASPointObject;
class GASPointProto;
class GASPointCtorFunction;

enum GFxPoint_Property
{
    GFxPoint_X,
    GFxPoint_Y,
    GFxPoint_NumProperties
};

typedef GPoint<GASNumber> GASPoint;

void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxPoint_NumProperties]);
void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASPoint &pt);

class GASPointObject : public GASObject
{
    friend class GASPointProto;

  protected:
    GASPointObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
    }
    GASPointObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASPointObject(GASEnvironment *penv); // 0x009C7060
    GASPointObject(GASEnvironment *penv, GASPointObject *po);

    virtual ObjectType GetObjectType() const
    {
        return Object_Point;
    }

    void GetProperties(GASStringContext *psc, GASValue params[GFxPoint_NumProperties]);       // 0x009C6730
    void SetProperties(GASStringContext *psc, const GASValue params[GFxPoint_NumProperties]); // 0x009C6770
    void GetProperties(GASEnvironment *penv, GASPoint &pt);
    void SetProperties(GASEnvironment *penv, const GASPoint &pt);

    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);
};

class GASPointProto : public GASPrototype<GASPointObject>
{
  public:
    GASPointProto(GASStringContext *psc, GASObject *pprototype,
                  const GASFunctionRef &constructor); // 0x009C79E0

    static void GlobalCtor(const GASFnCall &fn);

    static const GASNameFunction FunctionTable[];

    static void add(const GASFnCall &fn);       // 0x009C70D0
    static void clone(const GASFnCall &fn);     // 0x009C7200
    static void equals(const GASFnCall &fn);    // 0x009C6BC0
    static void normalize(const GASFnCall &fn); // 0x009C6F80
    static void offset(const GASFnCall &fn);    // 0x009C6C90
    static void subtract(const GASFnCall &fn);  // 0x009C72D0
    static void toString(const GASFnCall &fn);  // 0x009C6D80
};

class GASPointCtorFunction : public GASCFunctionObject
{
  protected:
    static const GASNameFunction StaticFunctionTable[];

    static void distance(const GASFnCall &fn);    // 0x009C6870
    static void interpolate(const GASFnCall &fn); // 0x009C7400
    static void polar(const GASFnCall &fn);       // 0x009C7550

  public:
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009C7C60
    GASPointCtorFunction(GASStringContext *psc);                    // 0x009C7BB0

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009C7C90
};

void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxPoint_NumProperties]);

#endif
#endif
