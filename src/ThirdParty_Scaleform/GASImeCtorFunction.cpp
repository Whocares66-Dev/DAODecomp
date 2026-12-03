// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASImeCtorFunction.h"
#include "gfx/GFxIMEManager.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxAsBroadcaster.h"

void EmptyNativeConstructor(const GASFnCall &fn);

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

// Shared ICF stub (0x009BD510).
void *GASImeCtorFunction::vf14_009BD510(void *)
{
    return 0;
}
