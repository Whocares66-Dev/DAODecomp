// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadVars.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GASLoadVarsLoaderCtorFunction.h"

// FUNCTION: 0x008CFFF0 GASLoadVarsObject::GetObjectType
#pragma inline_depth(0)
GASObjectInterface::ObjectType EmitGASLoadVarsObjectGetObjectType(const GASLoadVarsObject *object)
{
    return object->GASLoadVarsObject::GetObjectType();
}
#pragma inline_depth()

// FUNCTION: 0x009BC210
bool GASLoadVarsObject::SetMember(GASEnvironment *env, const GASString &name, const GASValue &value,
                                  const GASPropFlags &)
{
    GASObject::SetMemberFlags(env->GetSC(), name, 0);
    return GASObject::SetMember(env, name, value, GASPropFlags(0));
}

// FUNCTION: 0x009BC250
void GASLoadVarsProto::getBytesLoaded(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
    GASValue *result = fn.Result;
    if (object->BytesLoadedCurrent < 0.0)
        result->SetUndefined();
    else
        result->SetNumber(object->BytesLoadedCurrent);
}

// FUNCTION: 0x009BC2D0
void GASLoadVarsProto::getBytesTotal(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
    GASValue *result = fn.Result;
    if (object->BytesLoadedTotal < 0.0)
        result->SetUndefined();
    else
        result->SetNumber(object->BytesLoadedTotal);
}

// FUNCTION: 0x009BC350
void GASLoadVarsProto::load(const GASFnCall &fn)
{
    if (!fn.NArgs)
    {
        fn.Result->SetBool(false);
        return;
    }
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
    GASString url = fn.Arg(0).ToString(fn.Env);
    object->BytesLoadedCurrent = 0.0;
    fn.Env->GetMovieRoot()->AddVarLoadQueueEntry(object, url.ToCStr());
    fn.Result->SetBool(true);
}

// FUNCTION: 0x009BC410 GASLoadVarsProto::GlobalCtor
void GASLoadVarsProto::GlobalCtor(const GASFnCall &call)
{
    if (call.ThisPtr && call.ThisPtr->GetObjectType() == GASObject::Object_LoadVars &&
        !call.ThisPtr->IsBuiltinPrototype())
        call.Result->SetAsObject(static_cast<GASLoadVarsObject *>(call.ThisPtr));
    else
        call.Result->SetNull();
}

// FUNCTION: 0x009BC470 GASPrototype<GASLoadVarsObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASLoadVarsObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x009BC4E0 `GASLoadVarsProto::ToString'::`7'::MemberVisitor::MemberVisitor
// FUNCTION: 0x009BC500 `GASLoadVarsProto::ToString'::`7'::MemberVisitor::Visit

// FUNCTION: 0x009BC620 GASLoadVarsProto::LoadVariables
bool GASLoadVarsProto::LoadVariables(GASEnvironment *env, GASObjectInterface *object, const GFxString &text)
{
    GFxString name, value;

    if (text.GetSize() == 0)
        return false;

    bool inName = true;

    const char *cursor;
    UInt32 chr = text.GetFirstCharAt(0, &cursor);
    while (chr)
    {
        if ((UInt32)'\r' == chr)
        {
            chr = '\n';
        }
        if ((UInt32)'&' == chr)
        {
            object->SetMember(env, env->CreateString(name), env->CreateString(value));
            name.Clear();
            value.Clear();
            inName = true;
        }
        else if (inName)
        {
            if ((UInt32)'=' == chr)
                inName = false;
            else
                name.AppendChar(chr);
        }
        else
            value.AppendChar(chr);
        chr = text.GetNextChar(&cursor);
    }

    if (name.GetLength() > 0)
        object->SetMember(env, env->CreateString(name), env->CreateString(value));
    return true;
}

// FUNCTION: 0x009BC8C0
GASLoadVarsLoaderCtorFunction::GASLoadVarsLoaderCtorFunction(GASStringContext *)
    : GASCFunctionObject(GASLoadVarsProto::GlobalCtor)
{
}

// FUNCTION: 0x009BC8E0
void GASLoadVarsProto::addRequestHeader(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GFxLog *log = fn.GetLog();
    if (log)
        log->LogScriptError("LoadVars.addRequestHeader is not implemented.");
}

// FUNCTION: 0x009BC920
void GASLoadVarsProto::decode(const GASFnCall &fn)
{
    if (fn.NArgs > 0)
    {
        CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
        GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
        GASString encoded = fn.Arg(0).ToString(fn.Env);
        GFxString decoded;
        GASGlobalContext::Unescape(encoded.ToCStr(), encoded.GetLength(), &decoded);
        LoadVariables(fn.Env, object, decoded);
    }
}

// FUNCTION: 0x009BCA00
void GASLoadVarsProto::send(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GFxLog *log = fn.GetLog();
    if (log)
        log->LogScriptError("LoadVars.send is not implemented.");
}

// FUNCTION: 0x009BCA40
void GASLoadVarsProto::sendAndLoad(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GFxLog *log = fn.GetLog();
    if (log)
        log->LogScriptError("LoadVars.sendAndLoad is not implemented.");
}

// FUNCTION: 0x009BCA80
void GASLoadVarsProto::ToString(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
    struct MemberVisitor : GASObjectInterface::MemberVisitor
    {
        GASEnvironment *Env;
        GFxString *Output;
        __declspec(noinline) MemberVisitor(GASEnvironment *env, GFxString *output) : Env(env), Output(output)
        {
        }
        virtual void Visit(const GASString &name, const GASValue &value, UByte)
        {
            GFxString text, escaped;
            text = name.ToCStr();
            GASGlobalContext::Escape(text.ToCStr(), text.GetSize(), &escaped);
            *Output += escaped;
            *Output += "=";
            escaped.Clear();
            text = value.ToString(Env).ToCStr();
            GASGlobalContext::Escape(text.ToCStr(), text.GetSize(), &escaped);
            *Output += escaped;
            *Output += "&";
        }
    };
    GFxString encoded;
    MemberVisitor visitor(fn.Env, &encoded);
    object->VisitMembers(fn.Env->GetSC(), &visitor, 0);
    encoded.Remove(encoded.GetLength() - 1, 1);
    fn.Result->SetString(fn.Env->CreateString(encoded));
}

// FUNCTION: 0x009BCB80
void GASLoadVarsObject::NotifyOnData(GASEnvironment *penv, GASString &source)
{
    penv->Push(source);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onData"), 1, penv->GetTopIndex());
    penv->Drop1();
}

// FUNCTION: 0x009BCC40
void GASLoadVarsProto::DefaultOnData(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
    GFxString source = fn.Arg(0).ToString(fn.Env).ToCStr();
    object->NotifyOnLoad(fn.Env, LoadVariables(fn.Env, object, fn.Arg(0).ToString(fn.Env).ToCStr()));
}

// FUNCTION: 0x009BCD60
GASLoadVarsObject::GASLoadVarsObject(GASEnvironment *penv)
{
    GASStringContext *psc = penv->GetSC();
    Set__proto__(psc, penv->GetPrototype(GASBuiltin_LoadVars));
    GASAsBroadcaster::Initialize(psc, this);
    CommonInit();
    // The object listens to itself so that its own onData/onLoad handlers receive the broadcasts.
    GASAsBroadcaster::AddListener(penv, this, this);
    GASObject::SetMemberRaw(psc, penv->CreateConstString("contentType"),
                            penv->CreateConstString("application/x-www-form-urlencoded"),
                            GASPropFlags::PropFlag_DontEnum);
    GASObject::SetMemberRaw(psc, penv->CreateConstString("loaded"), GASValue(), GASPropFlags::PropFlag_DontEnum);
}

// FUNCTION: 0x009BCFF0 GASPrototype<GASLoadVarsObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASLoadVarsObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009BD0A0
GASObject *GASLoadVarsLoaderCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASLoadVarsObject(penv);
}

// FUNCTION: 0x009BD0D0
GASLoadVarsProto::GASLoadVarsProto(GASStringContext *context, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASLoadVarsObject>(context, prototype, constructor)
{
    InitFunctionMembers(context, FunctionTable, prototype);
    const GASPropFlags flags(GASPropFlags::PropFlag_DontEnum);
    const GASValue onData(DefaultOnData);
    SetConstMemberRaw(context, "onData", onData, flags);
}

// FUNCTION: 0x009BD150 GASLoadVarsLoaderCtorFunction::Register
GASFunctionRef GASLoadVarsLoaderCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASLoadVarsLoaderCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASLoadVarsProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_LoadVars, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_LoadVars), GASValue(ctor));
    return ctor;
}

// The same code as GASStyleSheetObject::NotifyOnLoad (0x009ADF20); the
// linker keeps one copy.
void GASLoadVarsObject::NotifyOnLoad(GASEnvironment *penv, bool success)
{
    penv->Push(success);
    GASAsBroadcaster::BroadcastMessage(penv, this, penv->CreateConstString("onLoad"), 1, penv->GetTopIndex());
    penv->Drop1();
}

const GASNameFunction GASLoadVarsProto::FunctionTable[] = {{"addRequestHeader", &GASLoadVarsProto::addRequestHeader},
                                                           {"decode", &GASLoadVarsProto::decode},
                                                           {"getBytesLoaded", &GASLoadVarsProto::getBytesLoaded},
                                                           {"getBytesTotal", &GASLoadVarsProto::getBytesTotal},
                                                           {"load", &GASLoadVarsProto::load},
                                                           {"send", &GASLoadVarsProto::send},
                                                           {"sendAndLoad", &GASLoadVarsProto::sendAndLoad},
                                                           {"toString", &GASLoadVarsProto::ToString},
                                                           {0, 0}};

// FUNCTION: 0x009BCEE0 GASPrototype<GASLoadVarsObject,GASEnvironment>::GASPrototype
