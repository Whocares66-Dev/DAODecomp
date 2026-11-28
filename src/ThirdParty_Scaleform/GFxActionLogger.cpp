// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxCharacter.h"

// FUNCTION: 0x00933F40
GFxActionLogger::GFxActionLogger(GFxCharacter *targetArg, const GFxString &suffixStrArg)
{
    GFxMovieRoot *rootVar = targetArg->GetMovieRoot();
    VerboseAction = rootVar->VerboseAction;
    VerboseActionErrors = !rootVar->SuppressActionErrors;
    LogSuffix = (char *)suffixStrArg.ToCStr();

    if (suffixStrArg == rootVar->GetMovieDef()->GetFileURL())
        UseSuffix = rootVar->LogRootFilenames;
    else
        UseSuffix = rootVar->LogChildFilenames;

    pLog = rootVar->GetCachedLog();
    if (UseSuffix)
    {

        if (!rootVar->LogLongFilenames)
        {
            for (SPInt iVar = suffixStrArg.GetLength(); iVar > 0; iVar--)
            {
                if (LogSuffix[iVar] == '/' || LogSuffix[iVar] == '\\')
                {
                    LogSuffix = LogSuffix + iVar + 1;
                    break;
                }
            }
        }
    }
}
