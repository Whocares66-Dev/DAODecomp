#ifndef INC_GFXSTAGE_H
#define INC_GFXSTAGE_H

#include "GRefCount.h"
#include "GFxCharacter.h"
#include "GFxObject.h"
#include "GFxPlayerImpl.h"

class GASStageObject;
class GASStageProto;
class GASStageCtorFunction;

class GASValue;

class GASStageObject : public GASObject
{
    friend class GASStageProto;

  protected:
    GASStageObject()
    {
    }
    GASStageObject(GASStringContext *)
    {
    }
    GASStageObject(GASStringContext *psc, GASObject *pprototype)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASStageObject(GASEnvironment *penv);

    virtual ObjectType GetObjectType() const
    {
        return Object_Stage;
    }
};

class GASStageProto : public GASPrototype<GASStageObject>
{
  public:
    GASStageProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);
};

class GASStageCtorFunction : public GASCFunctionObject
{
    GWeakPtr<GFxMovieRoot> MovieRoot;

  public:
    GASStageCtorFunction(GASStringContext *psc, GFxMovieRoot *movieRoot);

    static GASFunctionRef Register(GASGlobalContext *pgc); // 0x009BE0C0

    bool GetMemberRaw(GASStringContext *psc, const GASString &name,
                      GASValue *val);                                                   // 0x009BD560
    virtual bool GetMember(GASEnvironment *penv, const GASString &name, GASValue *val); // 0x009BD890 (slot 6)
    bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val, const GASPropFlags &flags);
    bool SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val, const GASPropFlags &flags);

    void NotifyOnResize(GASEnvironment *penv);
    static void NotifyOnResize(const GASFnCall &fn);
};

#endif
