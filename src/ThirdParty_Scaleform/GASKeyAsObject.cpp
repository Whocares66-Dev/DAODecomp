// FLAGS: /O2 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxFunction.h"
#include "gfx/GASKeyAsObject.h"

// FUNCTION: 0x00934320
void GASKeyAsObject::KeyIsDown(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyIsDown needs one Argument (the key code)\n");
        return;
    }

    int codeVar = fnArg.Arg(0).ToInt32(fnArg.Env);

    GASKeyAsObject* koVar = (GASKeyAsObject*)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetBool(koVar->IsKeyDown(codeVar));
}

// FUNCTION: 0x00934380
void GASKeyAsObject::KeyIsToggled(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyIsToggled needs one Argument (the key code)\n");
        return;
    }

    int codeVar = fnArg.Arg(0).ToInt32(fnArg.Env);

    GASKeyAsObject* koVar = (GASKeyAsObject*)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetBool(koVar->IsKeyToggled(codeVar));
}

// FUNCTION: 0x00938AC0
void GASKeyAsObject::NotifyListeners(GASStringContext* scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg, int eventIdArg)
{
    LastKeyCode = codeArg;
    LastAsciiCode = asciiArg;
    LastWcharCode = wcharCodeArg;

    if (Listeners.size() > 0)
    {
        GTL::garray<GWeakPtr<GRefCountBaseImpl> > listenerWeakRefsVar = ListenerWeakRefs;
        GTL::garray<GASObjectInterface*> listenersVar = Listeners;

        UPInt iVar;
        UPInt nVar = listenersVar.size();
        for (iVar = 0; iVar < nVar; iVar++)
        {
            GPtr<GRefCountBaseImpl> listernerRefVar = listenerWeakRefsVar[iVar];

            if (listernerRefVar)
            {
                GASValue methodVar;
                GASObjectInterface* listenerVar = listenersVar[iVar];
                GASStringContext* sctempVar = scArg;
                if (listenerVar->IsASCharacter())
                    sctempVar = listenerVar->ToASCharacter()->GetASEnvironment()->GetSC();

                if (listenerVar &&
                    listenerVar->GetMemberRaw(sctempVar, GFxEventId(UByte(eventIdArg)).GetFunctionName(sctempVar), &methodVar))
                {
                    GAS_Invoke(methodVar, NULL, listenerVar, NULL, 0, 0, NULL);
                }
            }
        }
    }
}
