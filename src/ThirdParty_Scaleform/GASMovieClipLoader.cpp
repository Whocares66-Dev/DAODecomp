// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxPlayerImpl.h"

extern const GASNameFunction g_gasMovieClipLoaderFunctionTable[];

// FUNCTION: 0x009AEAE0 std::ghash_set<>::clear

// FUNCTION: 0x009AEB50 GASMovieClipLoader::~GASMovieClipLoader

// FUNCTION: 0x009AEBB0 GASMovieClipLoader::GetObjectType

#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASMovieClipLoaderGetObjectType(const GASMovieClipLoader *p)
{
    return p->GASMovieClipLoader::GetObjectType();
}

#pragma inline_depth()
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

// FUNCTION: 0x009BAD80 GASMovieClipLoader::commonInit
void GASMovieClipLoader::commonInit(GASEnvironment *env)
{
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_MovieClipLoader));
    GASAsBroadcaster::Initialize(env->GetSC(), this);
}

// FUNCTION: 0x009BADD0
void GASMovieClipLoaderProto::LoadClip(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs >= 2)
    {
        GASMovieClipLoader *loader = 0;
        if (fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_MovieClipLoader)
            loader = static_cast<GASMovieClipLoader *>(fn.ThisPtr);

        GASString url = fn.Arg(0).ToString(fn.Env);
        GPtr<GFxASCharacter> target;
        if (fn.Arg(1).IsCharacter())
            target = fn.Arg(1).ToASCharacter(fn.Env);
        else
            target = fn.Env->FindTarget(fn.Arg(1).ToString(fn.Env));
        if (target)
        {
            const char *urlText = url.ToCStr();
            fn.Env->GetMovieRoot()->AddLoadQueueEntry(target, urlText, GFxLoadQueueEntry::LM_None, loader);
        }
        else
        {
            const char *tail = "";
            bool caseSensitive = fn.Env->GetTarget()->IsCaseSensitive();
            int level = GFxMovieRoot::ParseLevelName(fn.Arg(1).ToString(fn.Env).ToCStr(), &tail, caseSensitive);
            if (level == -1)
                return;
            const char *urlText = url.ToCStr();
            fn.Env->GetMovieRoot()->AddLoadQueueEntry(fn.Arg(1).ToString(fn.Env).ToCStr(), urlText, fn.Env,
                                                      GFxLoadQueueEntry::LM_None, loader);
        }
        fn.Result->SetBool(true);
    }
}

// FUNCTION: 0x009BB000
void GASMovieClipLoaderProto::UnloadClip(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs >= 1)
    {
        GPtr<GFxASCharacter> target;
        if (fn.Arg(0).IsCharacter())
            target = fn.Arg(0).ToASCharacter(fn.Env);
        else
            target = fn.Env->FindTarget(fn.Arg(0).ToString(fn.Env));
        if (target)
        {
            fn.Env->GetMovieRoot()->AddLoadQueueEntry(target, "", GFxLoadQueueEntry::LM_None, 0);
            fn.Result->SetBool(true);
        }
    }
}

// FUNCTION: 0x009BB0F0
GASMovieClipLoaderCtorFunction::GASMovieClipLoaderCtorFunction(GASStringContext *) : GASCFunctionObject(GlobalCtor)
{
}

// FUNCTION: 0x009BB230 std::ghash<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::get

// FUNCTION: 0x009BB290 std::ghash_set<>::set_raw_capacity

// FUNCTION: 0x009BB410
void GASMovieClipLoader::NotifyOnLoadStart(GASEnvironment *penv, GFxASCharacter *target)
{
    penv->Push(target);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoadStart"), 1, penv->GetTopIndex());
    penv->Drop1();
}

// FUNCTION: 0x009BB4D0
void GASMovieClipLoader::NotifyOnLoadInit(GASEnvironment *env, GFxASCharacter *target)
{
    env->Push(target);
    GASAsBroadcaster::BroadcastMessage(env, this, env->CreateConstString("onLoadInit"), 1, env->GetTopIndex());
    env->Drop(1);
}

// FUNCTION: 0x009BB590
void GASMovieClipLoaderProto::GetProgress(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        fn.Result->SetUndefined();
        if (fn.ThisPtr->GetObjectType() != Object_MovieClipLoader)
            return;
        GASMovieClipLoader *loader = static_cast<GASMovieClipLoader *>(fn.ThisPtr);
        GPtr<GASObject> progress = *new GASObject(fn.Env);
        GASString path = fn.Arg(0).ToString(fn.Env);
        const GASMovieClipLoader::ProgressDesc *desc = loader->ProgressInfo.get(path.ToCStr());
        if (desc)
        {
            progress->SetConstMemberRaw(fn.Env->GetSC(), "bytesLoaded", GASValue(desc->LoadedBytes));
            progress->SetConstMemberRaw(fn.Env->GetSC(), "bytesTotal", GASValue(desc->TotalBytes));
        }
        fn.Result->SetAsObject(progress);
    }
}

// FUNCTION: 0x009BB890
void GASMovieClipLoader::NotifyOnLoadComplete(GASEnvironment *penv, GFxASCharacter *target, int status)
{
    penv->Push(status);
    penv->Push(target);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoadComplete"), 2, penv->GetTopIndex());
    penv->Drop2();
}

// FUNCTION: 0x009BB960
void GASMovieClipLoader::NotifyOnLoadError(GASEnvironment *penv, GFxASCharacter *target, const char *errorCode,
                                           int status)
{
    penv->Push(status);
    penv->Push(penv->CreateConstString(errorCode));
    penv->Push(target);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoadError"), 3, penv->GetTopIndex());
    penv->Drop3();
}

// FUNCTION: 0x009BB110 std::ghashset_entry<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf>
// FUNCTION: 0x009BB150 std::ghash_set<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf> >::find_index_core<GFxString>
// FUNCTION: 0x009BB700 std::ghash_set<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor> >
// FUNCTION: 0x009BBA90 std::ghash_set<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>::node_ref>
// FUNCTION: 0x009BBC70 std::ghash<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor,std::ghash_node<GFxString,GASMovieClipLoader::ProgressDesc,GFxString::NoCaseHashFunctor>,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::add

const GASNameFunction g_gasMovieClipLoaderFunctionTable[] = {{"getProgress", &GASMovieClipLoaderProto::GetProgress},
                                                             {"loadClip", &GASMovieClipLoaderProto::LoadClip},
                                                             {"unloadClip", &GASMovieClipLoaderProto::UnloadClip},
                                                             {0, 0}};

// FUNCTION: 0x009BBCD0
GASMovieClipLoader::GASMovieClipLoader(GASEnvironment *penv)
{
    commonInit(penv);
}

// FUNCTION: 0x009BBD00
void GASMovieClipLoader::NotifyOnLoadProgress(GASEnvironment *penv, GFxASCharacter *ptarget, int loadedBytes,
                                              int totalBytes)
{
    if (ptarget)
    {
        GFxString path;
        ptarget->GetAbsolutePath(&path);
        ProgressDesc *pprogress = ProgressInfo.get(path.ToCStr());
        if (pprogress)
        {
            pprogress->LoadedBytes = loadedBytes;
            pprogress->TotalBytes = totalBytes;
        }
        else
            ProgressInfo.add(path, ProgressDesc(loadedBytes, totalBytes));
    }
    penv->Push(totalBytes);
    penv->Push(loadedBytes);
    penv->Push(ptarget);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoadProgress"), 3, penv->GetTopIndex());
    penv->Drop3();
}

// FUNCTION: 0x009BBEB0 GASPrototype<GASMovieClipLoader,GASEnvironment>::GASPrototype
template GASPrototype<GASMovieClipLoader, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                        const GASFunctionRef &);

// FUNCTION: 0x009BBFD0 GASMovieClipLoaderCtorFunction::CreateNewObject
GASObject *GASMovieClipLoaderCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASMovieClipLoader(env);
}

// FUNCTION: 0x009BC000
GASMovieClipLoaderProto::GASMovieClipLoaderProto(GASStringContext *context, GASObject *prototype,
                                                 const GASFunctionRef &constructor)
    : GASPrototype<GASMovieClipLoader>(context, prototype, constructor)
{
    InitFunctionMembers(context, g_gasMovieClipLoaderFunctionTable, prototype);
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
