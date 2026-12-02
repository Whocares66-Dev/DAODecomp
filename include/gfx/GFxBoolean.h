#ifndef INC_GFXBOOLEAN_H
#define INC_GFXBOOLEAN_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

class GASBooleanObject;
class GASBooleanProto;
class GASBooleanCtorFunction;

class GASBooleanObject : public GASObject
{
  protected:
    bool Value;

    void CommonInit(GASEnvironment *penv);

  public:
    GASBooleanObject(GASStringContext *scArg = 0) : GASObject(), Value(0)
    {
        GUNUSED(scArg);
    }
    GASBooleanObject(GASStringContext *psc, GASObject *pprototype) : GASObject(), Value(0)
    {
        Set__proto__(psc, pprototype);
    }
    GASBooleanObject(GASEnvironment *penv);
    GASBooleanObject(GASEnvironment *penv, bool val);
    virtual const char *GetTextValue(GASEnvironment *penv = 0) const;

    ObjectType GetObjectType() const
    {
        return Object_Boolean;
    }

    virtual void SetValue(GASEnvironment *penv, const GASValue &);
    virtual GASValue GetValue() const;

    static bool InvokePrimitiveMethod(const GASFnCall &fnCall, const GASString &methodName);
};

class GASBooleanProto : public GASPrototype<GASBooleanObject>
{
  public:
    GASBooleanProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);
};

class GASBooleanCtorFunction : public GASCFunctionObject
{
  public:
    GASBooleanCtorFunction(GASStringContext *psc);
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009B9800

    virtual GASObject *CreateNewObject(GASStringContext *) const
    {
        return new GASBooleanObject();
    }

    static void GlobalCtor(const GASFnCall &fn);
    static GASFunctionRef Register(GASGlobalContext *gc);
};

#endif
