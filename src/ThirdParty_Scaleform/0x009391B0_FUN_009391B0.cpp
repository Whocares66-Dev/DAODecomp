// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFunctions.h"
#include "gfx/GFxAction.h"

// FUNCTION: 0x009391B0
GASValue* GASEnvironment::FindLocal(const GASString& varnameArg)
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar) return 0;
        do {
            GASValue* trVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive());
            if (trVar)
                return trVar;
            int version = (int)GetVersion();
            if (version >= 5 && GetBuiltin(GASBuiltin_arguments).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            if (version >= 6 && GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return 0;
}
