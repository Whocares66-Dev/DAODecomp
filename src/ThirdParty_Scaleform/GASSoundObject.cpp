// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxSoundObject.h"
#include "gfx/GASSoundCtorFunction.h"

void EmptyNativeConstructor(const GASFnCall &fn);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern const GASNameFunction g_gasSoundFunctionTable[];

// FUNCTION: 0x009B99D0
void GASSoundProto::GetBytesLoaded(const GASFnCall &fn)
{
    GASValue *result = fn.Result;
    if (result->T.Type >= GASValue::STRING)
        result->DropRefs();
    result->NV.Int32Value = 0;
    _ReadWriteBarrier();
    result->T.Type = GASValue::INTEGER;
}

// FUNCTION: 0x009B9A00 GASSoundObject::GASSoundObject
GASSoundObject::GASSoundObject(GASEnvironment *env) : SoundId(0)
{
    GASStringContext *sc = env->GetSC();
    Set__proto__(sc, env->GetPrototype(GASBuiltin_Sound));
}

// FUNCTION: 0x009B9A70 GASSoundObject::~GASSoundObject

// FUNCTION: 0x009B9AE0 GASSoundCtorFunction::CreateNewObject
GASObject *GASSoundCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASSoundObject(env);
}

// FUNCTION: 0x009B9B10 GASPrototype<GASSoundObject,GASEnvironment>::GASPrototype
template GASPrototype<GASSoundObject, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                    const GASFunctionRef &);

// FUNCTION: 0x009B9CA0
GASSoundProto::GASSoundProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASSoundObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasSoundFunctionTable, prototype);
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

// FUNCTION: 0x009BE240
void GASSoundProto::GetTransform(const GASFnCall &fn)
{
    GASValue *result = fn.Result;
    result->DropRefs();
    result->T.Type = GASValue::UNDEFINED;
}

// Shared ICF stub (0x005BDCF0).
void GASSoundProto::GlobalCtor(const GASFnCall &)
{
}

const GASNameFunction g_gasSoundFunctionTable[] = {{"attachSound", &EmptyNativeConstructor},
                                                   {"getBytesLoaded", &GASSoundProto::GetBytesLoaded},
                                                   {"getBytesTotal", &GASSoundProto::GetBytesLoaded},
                                                   {"getPan", &GASSoundProto::GetBytesLoaded},
                                                   {"getTransform", &GASSoundProto::GetTransform},
                                                   {"getVolume", &GASSoundProto::GetBytesLoaded},
                                                   {"loadSound", &EmptyNativeConstructor},
                                                   {"setPan", &EmptyNativeConstructor},
                                                   {"setTransform", &EmptyNativeConstructor},
                                                   {"setVolume", &EmptyNativeConstructor},
                                                   {"start", &EmptyNativeConstructor},
                                                   {"stop", &EmptyNativeConstructor},
                                                   {0, 0}};
