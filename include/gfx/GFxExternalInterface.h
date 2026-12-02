#ifndef INC_GFXEXTINTF_H
#define INC_GFXEXTINTF_H

#include "GRefCount.h"
#include "GFxCharacter.h"
#include "GFxObject.h"
#include "GFxPlayerImpl.h"

class GASExternalInterface;
class GASExternalInterfaceProto;
class GASExternalInterfaceCtorFunction;

class GASValue;

class GASExternalInterface : public GASObject
{
    friend class GASExternalInterfaceProto;

  protected:
    GASExternalInterface()
    {
    }
    GASExternalInterface(GASStringContext *)
    {
    }
    GASExternalInterface(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASExternalInterface(GASEnvironment *penv);

    virtual ObjectType GetObjectType() const
    {
        return Object_Stage;
    }
};

class GASExternalInterfaceProto : public GASPrototype<GASExternalInterface>
{
  public:
    GASExternalInterfaceProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);
};

class GASExternalInterfaceCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

  public:
    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009CBB80
    GASExternalInterfaceCtorFunction(GASStringContext *psc);

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009CBBF0

    bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val);

    static void AddCallback(const GASFnCall &fn);
    static void Call(const GASFnCall &fn);
};

#endif
