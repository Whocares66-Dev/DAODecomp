// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSoundObject.h"
#include "gfx/GASSoundCtorFunction.h"

// FUNCTION: 0x009B9A00 GASSoundObject::GASSoundObject
GASSoundObject::GASSoundObject(GASEnvironment *env) : SoundId(0)
{
    GASStringContext *sc = env->GetSC();
    Set__proto__(sc, env->GetPrototype(GASBuiltin_Sound));
}

// FUNCTION: 0x009B9A70 GASSoundObject::~GASSoundObject

// FUNCTION: 0x009B9B10 GASPrototype<GASSoundObject,GASEnvironment>::GASPrototype
template GASPrototype<GASSoundObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                    const GASFunctionRef &);

// FUNCTION: 0x009B9AE0 GASSoundCtorFunction::CreateNewObject
GASObject *GASSoundCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASSoundObject(env);
}

// FUNCTION: 0x009B9CE0 GASSoundCtorFunction::Register
GASFunctionRef GASSoundCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASSoundCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASSoundProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_Sound, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_Sound), GASValue(ctor));
    return ctor;
}

// Shared ICF stub (0x005BDCF0).
void GASSoundProto::GlobalCtor(const GASFnCall &)
{
}
