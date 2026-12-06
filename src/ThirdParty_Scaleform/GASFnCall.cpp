// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x00982E10
bool GASFnCall::IsVerboseActionErrors() const
{
    return Env->IsVerboseActionErrors();
}

// FUNCTION: 0x00982E20
bool GASFnCall::CheckThisPtr(UInt type) const
{
    if (ThisPtr && ThisPtr->GetObjectType() == (GASObjectInterface::ObjectType)type)
        return true;
    return false;
}

// FUNCTION: 0x00982E40
void GASFnCall::ThisPtrError(const char *className, const char *psrcfile, int line) const
{
    GUNUSED2(psrcfile, line);
    Env->LogScriptError("Error: Null or invalid 'this' is used for a method of %s class.\n", className);
}
