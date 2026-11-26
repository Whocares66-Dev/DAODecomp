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
    GASPointObject(GASStringContext *scArg = 0) { GUNUSED(scArg); }
    public:
    GASPointObject(GASEnvironment* penv);
    GASPointObject(GASEnvironment* penv, GASPointObject* po);

    virtual ObjectType GetObjectType() const { return Object_Point; }

    void GetProperties(GASStringContext *psc, GASValue params[GFxPoint_NumProperties]);
    void SetProperties(GASStringContext *psc, const GASValue params[GFxPoint_NumProperties]);
    void GetProperties(GASEnvironment *penv, GASPoint &pt);
    void SetProperties(GASEnvironment *penv, const GASPoint &pt);

    virtual bool GetMember(GASEnvironment* penv, const GASString& name, GASValue* val);
};

class GASPointProto : public GASPrototype<GASPointObject>
{
    public:
    GASPointProto(GASStringContext *psc, GASObject* pprototype, const GASFunctionRef& constructor);

    static void GlobalCtor(const GASFnCall& fn);

    static const GASNameFunction FunctionTable[];

    static void Add(const GASFnCall& fn);
    static void Clone(const GASFnCall& fn);
    static void Equals(const GASFnCall& fn);
    static void Normalize(const GASFnCall& fn);
    static void Offset(const GASFnCall& fn);
    static void Subtract(const GASFnCall& fn);
    static void ToString(const GASFnCall& fn);
};

class GASPointCtorFunction : public GASCFunctionObject
{
    protected:
    static const GASNameFunction StaticFunctionTable[];

    static void Distance(const GASFnCall& fn);
    static void Interpolate(const GASFnCall& fn);
    static void Polar(const GASFnCall& fn);

    public:
    GASPointCtorFunction (GASStringContext *psc);
};

void GFxObject_GetPointProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxPoint_NumProperties]);

#endif
#endif
