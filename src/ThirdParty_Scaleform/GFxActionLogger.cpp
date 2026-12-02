// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxCharacter.h"

// GAS_Invoke destroys its call frame inline.
inline GASFnCall::~GASFnCall()
{
}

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

// FUNCTION: 0x00934040
bool GAS_Invoke(const GASValue &method, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                int nargs, int firstArgBottomIndex, const char *pmethodName)
{
    GASFunctionRef func = method.ToFunction(penv);
    if (presult)
        presult->SetUndefined();
    if (func != NULL)
    {
        func.Invoke(GASFnCall(presult, pthisPtr, penv, nargs, firstArgBottomIndex), pmethodName);
        return true;
    }
    else
    {
        if (penv && penv->IsVerboseActionErrors())
            penv->LogScriptError("Error: Invoked method is not a function\n");
    }
    return false;
}

// FUNCTION: 0x00934120
bool GAS_Invoke(const GASValue &method, GASValue *presult, const GASValue &thisPtr, GASEnvironment *penv, int nargs,
                int firstArgBottomIndex, const char *pmethodName)
{
    GASFunctionRef func = method.ToFunction(penv);
    if (presult)
        presult->SetUndefined();
    if (func != NULL)
    {
        func.Invoke(GASFnCall(presult, thisPtr, penv, nargs, firstArgBottomIndex), pmethodName);
        return true;
    }
    else
    {
        if (penv && penv->IsVerboseActionErrors())
            penv->LogScriptError("Error: Invoked method is not a function\n");
    }
    return false;
}
