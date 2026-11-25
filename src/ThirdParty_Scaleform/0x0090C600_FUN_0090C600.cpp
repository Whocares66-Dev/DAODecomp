// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxString.h"

// Removes the trailing path component after the last slash.
// FUNCTION: 0x0090C600
bool FUN_0090C600(GFxString* pathArg)
{
    SPInt iVar;
    for (iVar = SPInt(pathArg->GetLength()) - 1; iVar >= 0; --iVar)
    {
        UInt32 charVar = pathArg->GetCharAt(iVar);
        if ((charVar == '/') || (charVar == '\\'))
        {
            *pathArg = pathArg->Substring(0, iVar + 1);
            break;
        }
    }
    return (iVar >= 0);
}
