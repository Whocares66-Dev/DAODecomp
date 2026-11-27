// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GASStyleSheetProto.h"
#include "gfx/GFxTextFormat.h"

inline GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &className, int nargs, int argsTopOff)
{
    return *OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

// FUNCTION: 0x009ADC30
void GASStyleSheetProto::transform(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, StyleSheet, "StyleSheet");
    GASStyleSheetObject* pthis = (GASStyleSheetObject*)fn.ThisPtr;
    if (!pthis)
        return;

    if (fn.NArgs < 1)
        return;

    GASObject* pobj = fn.Arg(0).ToObject(fn.Env);
    if (!pobj)
        return;

    GPtr<GASObject> ptf = fn.Env->OperatorNew(fn.Env->GetBuiltin(GASBuiltin_TextFormat));

    CSSTextFormatLoader loader(fn.Env, static_cast<GASTextFormatObject*>(ptf.GetPtr()));
    pobj->VisitMembers(fn.Env->GetSC(), &loader, 0);
    fn.Result->SetAsObject(ptf);
}
