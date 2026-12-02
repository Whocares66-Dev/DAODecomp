// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadVars.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GASLoadVarsLoaderCtorFunction.h"

template <> GASPrototype<GASLoadVarsObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <>
void GASPrototype<GASLoadVarsObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);

// FUNCTION: 0x009BC410 GASLoadVarsProto::GlobalCtor
void GASLoadVarsProto::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_LoadVars && !fn.ThisPtr->IsBuiltinPrototype())
        fn.Result->SetAsObject(static_cast<GASLoadVarsObject *>(fn.ThisPtr));
    else
        fn.Result->SetNull();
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

// FUNCTION: 0x009BC620 GASLoadVarsProto::LoadVariables
bool GASLoadVarsProto::LoadVariables(GASEnvironment *penv, GASObjectInterface *pchar, const GFxString &data)
{
    GFxString name, value;

    if (data.GetSize() == 0)
        return false;

    bool parseName = true;

    const char *pstr;
    UInt32 c = data.GetFirstCharAt(0, &pstr);
    while (c)
    {
        if ((UInt32)'\r' == c)
        {
            c = '\n';
        }
        if ((UInt32)'&' == c)
        {
            pchar->SetMember(penv, penv->CreateString(name), penv->CreateString(value));
            name.Clear();
            value.Clear();
            parseName = true;
        }
        else if (parseName)
        {
            if ((UInt32)'=' == c)
                parseName = false;
            else
                name.AppendChar(c);
        }
        else
            value.AppendChar(c);
        c = data.GetNextChar(&pstr);
    }

    if (name.GetLength() > 0)
        pchar->SetMember(penv, penv->CreateString(name), penv->CreateString(value));
    return true;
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

// FUNCTION: 0x009BCC40
void GASLoadVarsProto::DefaultOnData(const GASFnCall &fn)
{
    CHECK_THIS_PTR(fn, LoadVars, "LoadVars");
    GASLoadVarsObject *object = static_cast<GASLoadVarsObject *>(fn.ThisPtr);
    GFxString source = fn.Arg(0).ToString(fn.Env).ToCStr();
    object->NotifyOnLoad(fn.Env, LoadVariables(fn.Env, object, fn.Arg(0).ToString(fn.Env).ToCStr()));
}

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

// FUNCTION: 0x009BCFF0 GASPrototype<GASLoadVarsObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASLoadVarsObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009BC470 GASPrototype<GASLoadVarsObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASLoadVarsObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x009BC4E0 `GASLoadVarsProto::ToString'::`7'::MemberVisitor::MemberVisitor
// FUNCTION: 0x009BC500 `GASLoadVarsProto::ToString'::`7'::MemberVisitor::Visit
