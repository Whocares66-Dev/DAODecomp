// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASImeProto.h"
#include "gfx/GASImeCtorFunction.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxSoundObject.h"

void EmptyNativeConstructor(const GASFnCall &fn);

extern const GASNameFunction g_gasImeFunctionTable[];

// FUNCTION: 0x009CAB10
GASImeCtorFunction::GASImeCtorFunction(GASStringContext *psc) : GASCFunctionObject(GASObjectProto::GlobalCtor)
{
    GASObjectInterface *pobj = this;
    GASAsBroadcaster::Initialize(psc, pobj);
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        pobj->SetConstMemberRaw(psc, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function),
                                GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                    GASPropFlags::PropFlag_DontEnum);
    }
    for (int i = 0; ConversionModes[i].Name; ++i)
    {
        pobj->SetMemberRaw(psc, psc->CreateConstString(ConversionModes[i].Name), GASValue(ConversionModes[i].Number),
                           GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                               GASPropFlags::PropFlag_DontEnum);
    }
}

// FUNCTION: 0x009CAC90
void GASImeCtorFunction::getConversionMode(const GASFnCall &fn)
{
    if (fn.Env)
    {
        GPtr<GFxIMEManager> ime = fn.Env->GetMovieRoot()->GetIMEManager();
        GASString mode = fn.Env->GetGC()->GetStringManager()->CreateConstString("UNKNOWN", 7);
        if (ime)
            mode = ime->GetConversionMode();
        fn.Result->SetString(mode);
    }
}

// FUNCTION: 0x009CAD40
void GASImeCtorFunction::setCompositionString(const GASFnCall &fn)
{
    if (fn.Env)
    {
        GPtr<GFxIMEManager> ime = fn.Env->GetMovieRoot()->GetIMEManager();
        bool enabled = false;
        if (ime)
            enabled = ime->SetCompositionString(fn.Arg(0).ToString(fn.Env).ToCStr());
        fn.Result->SetBool(enabled);
    }
}

// FUNCTION: 0x009CADE0
void GASImeCtorFunction::setConversionMode(const GASFnCall &fn)
{
    if (fn.Env)
    {
        GPtr<GFxIMEManager> ime = fn.Env->GetMovieRoot()->GetIMEManager();
        bool enabled = false;
        if (ime)
            enabled = ime->SetConversionMode(static_cast<UInt>(fn.Arg(0).ToNumber(fn.Env)));
        fn.Result->SetBool(enabled);
    }
}

// FUNCTION: 0x009CAE90
void GASImeCtorFunction::setEnabled(const GASFnCall &fn)
{
    if (fn.Env)
    {
        GPtr<GFxIMEManager> ime = fn.Env->GetMovieRoot()->GetIMEManager();
        bool enabled = false;
        if (ime)
            enabled = ime->SetEnabled(fn.Arg(0).ToBool(fn.Env));
        fn.Result->SetBool(enabled);
    }
}

// FUNCTION: 0x009CAF10
void GASImeCtorFunction::getEnabled(const GASFnCall &fn)
{
    if (fn.Env)
    {
        GPtr<GFxIMEManager> ime = fn.Env->GetMovieRoot()->GetIMEManager();
        if (ime)
        {
            const bool enabled = ime->GetEnabled();
            GASValue *result = fn.Result;
            result->DropRefs();
            result->V.BooleanValue = enabled;
            result->T.Type = GASValue::BOOLEAN;
        }
    }
}

// FUNCTION: 0x009CAF70 GASPrototype<GASIme,GASEnvironment>::GASPrototype

// FUNCTION: 0x009CB070 GASPrototype<GASIme,GASEnvironment>::~GASPrototype
template GASPrototype<GASIme, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009CB120
GASImeProto::GASImeProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASIme, GASEnvironment>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasImeFunctionTable, prototype);
}

const GASNameFunction GASImeCtorFunction::StaticFunctionTable[] = {
    {"doConversion", &EmptyNativeConstructor},
    {"getConversionMode", &GASImeCtorFunction::getConversionMode},
    {"getEnabled", &GASImeCtorFunction::getEnabled},
    {"setCompositionString", &GASImeCtorFunction::setCompositionString},
    {"setConversionMode", &GASImeCtorFunction::setConversionMode},
    {"setEnabled", &GASImeCtorFunction::setEnabled},
    {0, 0}};

const GASNameNumber GASImeCtorFunction::ConversionModes[] = {{"ALPHANUMERIC_FULL", 0},
                                                             {"ALPHANUMERIC_HALF", 1},
                                                             {"CHINESE", 2},
                                                             {"JAPANESE_HIRAGANA", 4},
                                                             {"JAPANESE_KATAKANA_FULL", 8},
                                                             {"JAPANESE_KATAKANA_HALF", 22},
                                                             {"KOREAN", 50},
                                                             {"UNKNOWN", 100},
                                                             {0, 0}};

const GASNameFunction g_gasImeFunctionTable[] = {{"addListener", &GASSoundProto::GetTransform},
                                                 {"doConversion", &GASSoundProto::GetTransform},
                                                 {"getConversionMode", &GASSoundProto::GetTransform},
                                                 {"getEnabled", &GASSoundProto::GetTransform},
                                                 {"setCompositionString", &GASSoundProto::GetTransform},
                                                 {"setConversionMode", &GASSoundProto::GetTransform},
                                                 {"setEnabled", &GASSoundProto::GetTransform},
                                                 {"removeListener", &GASSoundProto::GetTransform},
                                                 {0, 0}};

// Shared ICF stub (0x009BD510).
void *GASImeCtorFunction::vf14_009BD510(void *)
{
    return 0;
}

// FUNCTION: 0x009CB160
GASFunctionRef GASImeCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASImeCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASImeProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_IME, proto);
    pgc->SystemPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_IME), GASValue(ctor));
    return ctor;
}
