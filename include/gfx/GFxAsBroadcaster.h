#ifndef INC_GFXASBROADCASTER_H
#define INC_GFXASBROADCASTER_H

#include "GFxAction.h"
#include "GFxCharacter.h"
#include "GFxObjectProto.h"

class GASAsBroadcaster;
class GASAsBroadcasterProto;
class GASAsBroadcasterCtorFunction;

class GASArrayObject;
class GASEnvironment;

class GASAsBroadcaster : public GASObject
{
  protected:
    struct ListenerObject
    {
        GPtr<GASObject> Object;
        GPtr<GFxASCharacter> Character;
    };
    GTL::garray<ListenerObject> Listeners;

    void commonInit(GASEnvironment *penv);

  public:
    GASAsBroadcaster(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
    }
    GASAsBroadcaster(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }
    GASAsBroadcaster(GASEnvironment *penv);

    virtual ObjectType GetObjectType() const
    {
        return Object_AsBroadcaster;
    }

    static bool Initialize(GASStringContext *psc, GASObjectInterface *pobj);
    static bool InitializeProto(GASStringContext *psc, GASObjectInterface *pobj);
    static bool InitializeInstance(GASStringContext *psc, GASObjectInterface *pobj);
    static bool AddListener(GASEnvironment *penv, GASObjectInterface *pthis, GASObjectInterface *plistener);
    static bool RemoveListener(GASEnvironment *penv, GASObjectInterface *pthis, GASObjectInterface *plistener);
    static bool BroadcastMessage(GASEnvironment *penv, GASObjectInterface *pthis, const GASString &eventName, int nArgs,
                                 int firstArgBottomIndex);
};

class GASAsBroadcasterProto : public GASPrototype<GASAsBroadcaster>
{
  public:
    GASAsBroadcasterProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static void AddListener(const GASFnCall &fn);
    static void BroadcastMessage(const GASFnCall &fn);
    static void RemoveListener(const GASFnCall &fn);
};

class GASAsBroadcasterCtorFunction : public GASCFunctionObject
{
    static const GASNameFunction StaticFunctionTable[];

    static void Initialize(const GASFnCall &fn);

  public:
    static GASFunctionRef Register(GASGlobalContext *gc); // 0x009A4D40
    GASAsBroadcasterCtorFunction(GASStringContext *psc);

    virtual GASObject *CreateNewObject(GASEnvironment *penv) const; // slot 12, 0x009A4CD0
};

#endif
