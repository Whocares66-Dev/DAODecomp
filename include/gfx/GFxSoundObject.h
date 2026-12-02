#ifndef INC_GFXSOUNDOBJECT_H
#define INC_GFXSOUNDOBJECT_H

#include "GFxAction.h"
#include "GFxObjectProto.h"

class GASSoundObject : public GASObject
{
  protected:
    GASSoundObject() : SoundId(0)
    {
    }
    GASSoundObject(GASStringContext *) : SoundId(0)
    {
    }
    GASSoundObject(GASStringContext *psc, GASObject *pprototype) : SoundId(0)
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GFxString Sound;
    int SoundId;

    GASSoundObject(GASEnvironment *envArg) : SoundId(0)
    {
        GASStringContext *scVar = envArg->GetSC();
        Set__proto__(scVar, envArg->GetPrototype(GASBuiltin_Sound));
    }
};

class GASSoundProto : public GASPrototype<GASSoundObject>
{
  public:
    GASSoundProto(GASStringContext *psc, GASObject *pprototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);

    static void Attach(const GASFnCall &fn);
    static void GetBytesLoaded(const GASFnCall &fn);
    static void GetBytesTotal(const GASFnCall &fn);
    static void GetPan(const GASFnCall &fn);
    static void GetTransform(const GASFnCall &fn);
    static void GetVolume(const GASFnCall &fn);
    static void LoadSound(const GASFnCall &fn);
    static void SetPan(const GASFnCall &fn);
    static void SetTransform(const GASFnCall &fn);
    static void SetVolume(const GASFnCall &fn);
    static void Start(const GASFnCall &fn);
    static void Stop(const GASFnCall &fn);
};

#endif
