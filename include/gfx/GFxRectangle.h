#ifndef INC_GFXRECTANGLE_H
#define INC_GFXRECTANGLE_H

#include "GFxObject.h"
#include "GFxObjectProto.h"

#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE

class GASRectangleObject;
class GASRectangleProto;

class GASValue;

enum GFxRectangle_Property
{
    GFxRectangle_X,
    GFxRectangle_Y,
    GFxRectangle_Width,
    GFxRectangle_Height,
    GFxRectangle_NumProperties
};

typedef GRect<GASNumber> GASRect;

class GASRectangleObject : public GASObject
{
    friend class GASRectangleProto;

  protected:
    GASRectangleObject(GASStringContext *scArg = 0)
    {
        GUNUSED(scArg);
    }
    GASRectangleObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASRectangleObject(const GASEnvironment *penv); // 0x009A7A00

    virtual ObjectType GetObjectType() const
    {
        return Object_Rectangle;
    }

    void GetProperties(GASStringContext *psc, GASValue params[GFxRectangle_NumProperties]);
    void SetProperties(GASStringContext *psc, const GASValue params[GFxRectangle_NumProperties]);
    void GetProperties(GASEnvironment *penv, GASRect &r);
    void SetProperties(const GASEnvironment *penv, const GASRect &r);

    virtual bool GetMember(GASEnvironment *penv, const GASString &name,
                           GASValue *val); // 0x009A7590
    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags()); // 0x009A77A0
};

class GASRectangleProto : public GASPrototype<GASRectangleObject>
{
  public:
    GASRectangleProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static const GASNameFunction FunctionTable[];

    static void Clone(const GASFnCall &fn);
    static void Contains(const GASFnCall &fn);
    static void ContainsPoint(const GASFnCall &fn);
    static void ContainsRectangle(const GASFnCall &fn);
    static void Equals(const GASFnCall &fn);
    static void Inflate(const GASFnCall &fn);
    static void InflatePoint(const GASFnCall &fn);
    static void Intersection(const GASFnCall &fn);
    static void Intersects(const GASFnCall &fn);
    static void IsEmpty(const GASFnCall &fn);
    static void Offset(const GASFnCall &fn);
    static void OffsetPoint(const GASFnCall &fn);
    static void SetEmpty(const GASFnCall &fn);
    static void ToString(const GASFnCall &fn);
    static void Union(const GASFnCall &fn);
};

#endif
#endif
