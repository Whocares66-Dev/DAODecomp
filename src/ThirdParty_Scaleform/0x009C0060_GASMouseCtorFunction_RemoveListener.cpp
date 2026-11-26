// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMouse.h"

// FUNCTION: 0x009C0060
void GASMouseCtorFunction::RemoveListener(const GASFnCall& fn)
{
    if (fn.NArgs < 1)
    {
        fn.Env->LogScriptError("Error: Mouse.removeListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject* listenerObj = fn.Arg(0).IsObject() ? fn.Arg(0).ToObject(fn.Env) : 0;
    GFxASCharacter* listenerChar = fn.Arg(0).ToASCharacter(fn.Env);
    GASObjectInterface* plistener;
    if (listenerObj)
        plistener = listenerObj;
    else
        plistener = listenerChar;

    if (plistener == NULL)
    {
        fn.Env->LogScriptError("Error: Mouse.removeListener passed a NULL object; ignored\n");
        return;
    }

    GASMouseCtorFunction* mo = static_cast<GASMouseCtorFunction*>(fn.ThisPtr);
    mo->CleanupListeners();

    for (int i = (int)mo->Listeners.size() - 1; i >= 0; --i)
    {
        if (mo->Listeners[i] == plistener)
        {
            mo->Listeners.remove(i);
            mo->ListenerWeakRefs.remove(i);
        }
    }
}
