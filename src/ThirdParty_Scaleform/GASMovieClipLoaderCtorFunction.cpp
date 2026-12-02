// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x009BAD10 GASMovieClipLoaderCtorFunction::GlobalCtor
void GASMovieClipLoaderCtorFunction::GlobalCtor(const GASFnCall &call)
{
    if (call.ThisPtr && call.ThisPtr->GetObjectType() == GASObject::Object_MovieClipLoader &&
        !call.ThisPtr->IsBuiltinPrototype())
    {
        GASMovieClipLoader *loader = static_cast<GASMovieClipLoader *>(call.ThisPtr);
        GASAsBroadcaster::AddListener(call.Env, loader, loader);
        call.Result->SetAsObject(loader);
    }
    else
        call.Result->SetNull();
}

// FUNCTION: 0x009BB0F0
GASMovieClipLoaderCtorFunction::GASMovieClipLoaderCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x009BBFD0 GASMovieClipLoaderCtorFunction::CreateNewObject
GASObject *GASMovieClipLoaderCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASMovieClipLoader(env);
}

// FUNCTION: 0x009BC050 GASMovieClipLoaderCtorFunction::Register
GASFunctionRef GASMovieClipLoaderCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASMovieClipLoaderCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASMovieClipLoaderProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_MovieClipLoader, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_MovieClipLoader), GASValue(ctor));
    return ctor;
}
