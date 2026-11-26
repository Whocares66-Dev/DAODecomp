// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFunctions.h"

#include "gfx/GFxAction.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxRandom.h"

#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxText.h"
#include "gfx/GFxColor.h"
#include "gfx/GFxTransform.h"
#include "gfx/GFxMatrix.h"
#include "gfx/GFxMovieClipLoader.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxColorTransform.h"
#include "gfx/GFxStage.h"

#include "gfx/GFxASString.h"
#include "gfx/GFxStringObject.h"

#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxBoolean.h"

#include "gfx/GFxTimers.h"

#include "gfx/GFxSoundObject.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxDate.h"
#include "gfx/GFxMouse.h"
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxSelection.h"
#include "gfx/GFxTextFormat.h"

#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxIMEManager.h"

#include "gfx/GFxFontResource.h"

#include "gfx/GFxCapabilities.h"
#include "gfx/GFxLoadVars.h"

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
#include "GFxASXmlNode.h"
#include "GFxASXml.h"
#endif
#endif

#include <stdio.h>
#include <stdlib.h>

#ifdef GFC_OS_WIN32
#define snprintf _snprintf
#endif

#ifdef GFC_OS_WII
#pragma opt_usedef_mem_limit 250
#endif

GFxActionLogger::GFxActionLogger(GFxCharacter *targetArg, const GFxString& suffixStrArg)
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
    if(UseSuffix)
    {

        if (!rootVar->LogLongFilenames)
        {
            for (SPInt iVar=suffixStrArg.GetLength() ; iVar>0; iVar--)
            {
                if (LogSuffix[iVar]=='/' || LogSuffix[iVar]=='\\')
                {
                    LogSuffix = LogSuffix+iVar+1;
                    break;
                }
            }
        }
    }
}

GINLINE void GFxActionLogger::LogScriptMessageVarg(LogMessageType messageType, const char* pfmt, va_list argList)
{
    if (UseSuffix)
    {
        char FmtBuffer[256];
        gfc_strcpy(FmtBuffer, 256, pfmt);
        if (FmtBuffer[strlen(FmtBuffer)-1]=='\n')
        FmtBuffer[strlen(FmtBuffer)-1]='\0';
        gfc_sprintf(FmtBuffer,256,"%s : %s\n", FmtBuffer, LogSuffix);
        pLog->LogMessageVarg(messageType,FmtBuffer,argList);

    }
    else
    pLog->LogMessageVarg(messageType,pfmt,argList);
}

void GFxActionLogger::LogScriptError(const char* fmtArg,...)
{
    va_list argListVar; va_start(argListVar, fmtArg);
    LogScriptMessageVarg(Log_ScriptError, fmtArg, argListVar);
    va_end(argListVar);
}

void GFxActionLogger::LogScriptWarning(const char* fmtArg,...)
{
    va_list argListVar; va_start(argListVar, fmtArg);
    LogScriptMessageVarg(Log_ScriptWarning, fmtArg, argListVar);
    va_end(argListVar);
}

void GFxActionLogger::LogScriptMessage(const char* fmtArg,...)
{
    va_list argListVar; va_start(argListVar, fmtArg);
    LogScriptMessageVarg(Log_ScriptMessage, fmtArg, argListVar);
    va_end(argListVar);
}

GINLINE void GFxActionLogger::LogDisasm(const unsigned char* instructionData)
{
#ifndef GFC_NO_FXPLAYER_VERBOSE_ACTION
    if (pLog && IsVerboseAction())
    {
        GFxDisasm da(pLog, GFxLog::Log_Action);
        da.LogDisasm(instructionData);
    }
#else
    GUNUSED(instructionData);
#endif
}

bool GAS_Invoke(const GASValue& methodArg,
GASValue* resultArg,
GASObjectInterface* thisArg,
GASEnvironment* envArg,
int nargsArg,
int firstArgBottomIndexArg)
{
    GASFunctionRef funcVar = methodArg.ToFunction();
    if (resultArg) resultArg->SetUndefined();
    if (funcVar != NULL)
    {
        funcVar(GASFnCall(resultArg, thisArg, envArg, nargsArg, firstArgBottomIndexArg));
        return true;
    }
    else
    {
        if (envArg && envArg->IsVerboseActionErrors())
        envArg->LogScriptError("Error: Invoked method is not a function\n");
    }

    return false;
}

bool GAS_Invoke(const GASValue& methodArg,
GASValue* resultArg,
const GASValue& thisArg,
GASEnvironment* envArg,
int nargsArg,
int firstArgBottomIndexArg)
{
    GASFunctionRef funcVar = methodArg.ToFunction();
    if (resultArg) resultArg->SetUndefined();
    if (funcVar != NULL)
    {
        funcVar(GASFnCall(resultArg, thisArg, envArg, nargsArg, firstArgBottomIndexArg));
        return true;
    }
    else
    {
        if (envArg && envArg->IsVerboseActionErrors())
        envArg->LogScriptError("Error: Invoked method is not a function\n");
    }

    return false;
}

bool GAS_InvokeParsed(const char* methodNameArg,
GASValue* resultArg,
GASObjectInterface* thisArg,
GASEnvironment* envArg,
const char* methodArgFmtArg,
va_list argsArg)
{
    if (!methodNameArg || *methodNameArg == '\0')
    return false;

    GFxASCharacter* newTargetVar = 0;
    GASValue methodVar, ownerVar;
    if (!envArg->GetVariable(envArg->CreateString(methodNameArg), &methodVar, NULL, &newTargetVar, &ownerVar))
    {
        envArg->LogScriptError("Error: Can't find method '%s' to invoke.\n", methodNameArg);
        return false;
    }

    GASFunctionRef funcVar = methodVar.ToFunction();
    if (funcVar == NULL)
    {
        envArg->LogScriptError("Error: Invoked method '%s' is not a function\n", methodNameArg);
        return false;
    }

    int nargsVar = 0;
    if (methodArgFmtArg)
    {
        int startingIndexVar = envArg->GetTopIndex();
        const char* pVar = methodArgFmtArg;
        for (;;)
        {
            char cVar = *pVar++;
            if (cVar == 0)
            {

                break;
            }
            else if (cVar == '%')
            {
                cVar = *pVar++;

                if (cVar == 'd')
                {

                    envArg->Push(va_arg(argsArg, int));
                }
                else if (cVar == 'u')
                {

                    envArg->Push(GASValue());
                }
                else if (cVar == 'n')
                {

                    envArg->Push(GASValue::NULLTYPE);
                }
                else if (cVar == 'b')
                {

                    envArg->Push(bool(va_arg(argsArg, int) != 0));
                }
                else if (cVar == 'f')
                {

                    envArg->Push((GASNumber)va_arg(argsArg, double));

                }
                else if (cVar == 'h')
                {
                    cVar = *pVar++;
                    if (cVar == 'f')
                    {

                        envArg->Push((GASNumber)va_arg(argsArg, double));
                        GFC_DEBUG_WARNING2(1, "InvokeParsed('%s','%s') - '%%hf' will be treated as double",
                        methodNameArg,
                        methodArgFmtArg);
                    }
                    else
                    {
                        envArg->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%h%c'\n",
                        methodNameArg,
                        methodArgFmtArg,
                        cVar);
                    }
                }
                else if (cVar == 's')
                {

                    envArg->Push(envArg->CreateString(va_arg(argsArg, const char *)));
                }
                else if (cVar == 'l')
                {
                    cVar = *pVar++;
                    if (cVar == 's')
                    {

                        envArg->Push(envArg->CreateString(va_arg(argsArg, const wchar_t *)));
                    }
                    else
                    {
                        envArg->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%l%c'\n",
                        methodNameArg,
                        methodArgFmtArg,
                        cVar);
                    }
                }
                else
                {

                    envArg->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%%c'\n",
                    methodNameArg,
                    methodArgFmtArg,
                    cVar);
                }
            }
            else
            {

                envArg->LogScriptError("Error: InvokeParsed('%s','%s') - invalid char '%c'\n",
                methodNameArg,
                methodArgFmtArg,
                cVar);
            }

            for (cVar = *pVar; cVar != '\0' && (cVar == ' ' || cVar == '\t' || cVar == ','); cVar = *++pVar)
            ;
        }

        nargsVar = envArg->GetTopIndex() - startingIndexVar;
        for (int iVar = 0; iVar < (nargsVar >> 1); iVar++)
        {
            int i0Var = startingIndexVar + 1 + iVar;
            int i1Var = startingIndexVar + nargsVar - iVar;
            GASSERT(i0Var < i1Var);

            GTL::gswap((envArg->Bottom(i0Var)), (envArg->Bottom(i1Var)));
        }
    }

    if (ownerVar.IsCharacter() || ownerVar.IsObject())
    thisArg = ownerVar.ToObjectInterface(envArg);
    else if (newTargetVar)
    thisArg = (GASObjectInterface*)newTargetVar;
    bool retValVar = GAS_Invoke(methodVar, resultArg, thisArg, envArg, nargsVar, envArg->GetTopIndex());
    envArg->Drop(nargsVar);

    return retValVar;
}

bool GAS_Invoke(const char* methodNameArg,
GASValue* resultArg,
GASObjectInterface* thisArg,
GASEnvironment* envArg,
int numArgsArg,
int firstArgBottomIndexArg)
{
    if (!methodNameArg || *methodNameArg == '\0')
    return false;

    GFxASCharacter* newTargetVar = 0;
    GASValue methodVar, ownerVar;
    if (!envArg->GetVariable(envArg->CreateString(methodNameArg), &methodVar, NULL, &newTargetVar, &ownerVar))
    {
        envArg->LogScriptError("Error: Can't find method '%s' to invoke.\n", methodNameArg);
        return false;
    }

    GASFunctionRef funcVar = methodVar.ToFunction();
    if (funcVar == NULL)
    {
        envArg->LogScriptError("Error: Invoked method '%s' is not a function\n", methodNameArg);
        return false;
    }

    if (ownerVar.IsCharacter() || ownerVar.IsObject())
    thisArg = ownerVar.ToObjectInterface(envArg);
    else if (newTargetVar)
    thisArg = (GASObjectInterface*)newTargetVar;
    return GAS_Invoke(methodVar, resultArg, thisArg, envArg, numArgsArg, firstArgBottomIndexArg);
}

#define MATH_WRAP_FUNC1(funcname) \
void GAS_Math_##funcname(const GASFnCall& fnArg) \
{ \
    GASNumber argVar = fnArg.Arg(0).ToNumber(fnArg.Env); \
    fnArg.Result->SetNumber((GASNumber)funcname(argVar)); \
}

// FUNCTION: 0x0092FFD0
MATH_WRAP_FUNC1(fabs);
MATH_WRAP_FUNC1(acos);
MATH_WRAP_FUNC1(asin);
MATH_WRAP_FUNC1(atan);
// FUNCTION: 0x00930100
MATH_WRAP_FUNC1(ceil);
MATH_WRAP_FUNC1(cos);
MATH_WRAP_FUNC1(exp);
// FUNCTION: 0x009301F0
MATH_WRAP_FUNC1(floor);
MATH_WRAP_FUNC1(log);
MATH_WRAP_FUNC1(sin);
MATH_WRAP_FUNC1(sqrt);
MATH_WRAP_FUNC1(tan);

#define MATH_WRAP_FUNC2_EXP(funcname, expr) \
void GAS_Math_##funcname(const GASFnCall& fnArg) \
{ \
    GASNumber arg0Var = fnArg.Arg(0).ToNumber(fnArg.Env); \
    GASNumber arg1Var = fnArg.Arg(1).ToNumber(fnArg.Env); \
    fnArg.Result->SetNumber((GASNumber)expr); \
}

// FUNCTION: 0x00930380
MATH_WRAP_FUNC2_EXP(atan2, (atan2(arg0Var, arg1Var)));
// FUNCTION: 0x009303F0
MATH_WRAP_FUNC2_EXP(max, (arg0Var > arg1Var ? arg0Var : arg1Var));
// FUNCTION: 0x00930460
MATH_WRAP_FUNC2_EXP(min, (arg0Var < arg1Var ? arg0Var : arg1Var));
// FUNCTION: 0x009304D0
MATH_WRAP_FUNC2_EXP(pow, (pow(arg0Var, arg1Var)));

void GAS_Math_random(const GASFnCall& fnArg)
{

#ifdef GFC_NO_DOUBLE
    fnArg.Result->SetNumber((GFxRandom::NextRandom() & 0x7FFFFF) / Float(UInt32(0x7FFFFF)));
#else
    fnArg.Result->SetNumber(GFxRandom::NextRandom() / double(UInt32(0xFFFFFFFF)));
#endif
}
// FUNCTION: 0x00930540
void GAS_Math_round(const GASFnCall& fnArg)
{

    GASNumber arg0Var = fnArg.Arg(0).ToNumber(fnArg.Env);
    fnArg.Result->SetNumber((GASNumber)floor(arg0Var + 0.5f));
}

GASObject* GFxAction_CreateMathGlobalObject(GASStringContext *scArg)
{

    GASObject* mathVar = new GASObject;

    mathVar->SetConstMemberRaw(scArg, "E", (GASNumber)2.7182818284590452354 );
    mathVar->SetConstMemberRaw(scArg, "LN2", (GASNumber)0.69314718055994530942 );
    mathVar->SetConstMemberRaw(scArg, "LOG2E", (GASNumber)1.4426950408889634074 );
    mathVar->SetConstMemberRaw(scArg, "LN10", (GASNumber)2.30258509299404568402 );
    mathVar->SetConstMemberRaw(scArg, "LOG10E", (GASNumber)0.43429448190325182765 );
    mathVar->SetConstMemberRaw(scArg, "PI", (GASNumber)3.14159265358979323846 );
    mathVar->SetConstMemberRaw(scArg, "SQRT1_2", (GASNumber)0.7071067811865475244 );
    mathVar->SetConstMemberRaw(scArg, "SQRT2", (GASNumber)1.4142135623730950488 );

    mathVar->SetConstMemberRaw(scArg, "abs", &GAS_Math_fabs);
    mathVar->SetConstMemberRaw(scArg, "acos", &GAS_Math_acos);
    mathVar->SetConstMemberRaw(scArg, "asin", &GAS_Math_asin);
    mathVar->SetConstMemberRaw(scArg, "atan", &GAS_Math_atan);
    mathVar->SetConstMemberRaw(scArg, "ceil", &GAS_Math_ceil);
    mathVar->SetConstMemberRaw(scArg, "cos", &GAS_Math_cos);
    mathVar->SetConstMemberRaw(scArg, "exp", &GAS_Math_exp);
    mathVar->SetConstMemberRaw(scArg, "floor", &GAS_Math_floor);
    mathVar->SetConstMemberRaw(scArg, "log", &GAS_Math_log);
    mathVar->SetConstMemberRaw(scArg, "random", &GAS_Math_random);
    mathVar->SetConstMemberRaw(scArg, "round", &GAS_Math_round);
    mathVar->SetConstMemberRaw(scArg, "sin", &GAS_Math_sin);
    mathVar->SetConstMemberRaw(scArg, "sqrt", &GAS_Math_sqrt);
    mathVar->SetConstMemberRaw(scArg, "tan", &GAS_Math_tan);

    mathVar->SetConstMemberRaw(scArg, "atan2", &GAS_Math_atan2);
    mathVar->SetConstMemberRaw(scArg, "max", &GAS_Math_max);
    mathVar->SetConstMemberRaw(scArg, "min", &GAS_Math_min);
    mathVar->SetConstMemberRaw(scArg, "pow", &GAS_Math_pow);

    return mathVar;
}

class GASKeyAsObject : public GASObject
{
    protected:

    GTL::garray<GWeakPtr<GRefCountBaseImpl> > ListenerWeakRefs;
    GTL::garray<GASObjectInterface*> Listeners;

    int LastKeyCode;
    UByte LastAsciiCode;
    UInt32 LastWcharCode;
    GWeakPtr<GFxKeyboardState> Keyboard;

    class KeyListener : public GFxKeyboardState::IListener
    {
        GASKeyAsObject *pOwner;

        public:

        KeyListener(GASKeyAsObject *ownerArg)
        { pOwner = ownerArg; }

        virtual void OnKeyDown(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            pOwner->NotifyListeners(scArg, codeArg, asciiArg, wcharCodeArg, GFxEventId::Event_KeyDown);
        }
        virtual void OnKeyUp(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            pOwner->NotifyListeners(scArg, codeArg, asciiArg, wcharCodeArg, GFxEventId::Event_KeyUp);
        }
        virtual void Update(int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
        {
            pOwner->Update(codeArg, asciiArg, wcharCodeArg);
        }
    };

    GPtr<KeyListener> pDelegateKeyListener;

    public:

    GASKeyAsObject(GFxKeyboardState* keyArg)
    : LastKeyCode(0), LastAsciiCode(0), LastWcharCode(0), Keyboard(keyArg)
    {
        pDelegateKeyListener = *new KeyListener(this);
    }

    ObjectType GetObjectType() const { return Object_Key; }

    KeyListener* GetDelegateListener() const
    {
        return pDelegateKeyListener;
    }

    void Update(int codeArg, UByte asciiArg, UInt32 wcharCodeArg)
    {
        LastKeyCode = codeArg;
        LastAsciiCode = asciiArg;
        LastWcharCode = wcharCodeArg;
    }

    void NotifyListeners(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg, int eventIdArg)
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
                    GASStringContext * sctempVar = scArg;
                    if (listenerVar->IsASCharacter())
                    sctempVar = listenerVar->ToASCharacter()->GetASEnvironment()->GetSC();

                    if (listenerVar
                    && listenerVar->GetMemberRaw(sctempVar, GFxEventId(UByte(eventIdArg)).GetFunctionName(sctempVar), &methodVar))
                    {

                        GAS_Invoke(methodVar, NULL, listenerVar, NULL , 0, 0);
                    }
                }
            }
        }
    }

    bool IsKeyDown(int codeArg)
    {
        GPtr<GFxKeyboardState> keyboardVar = this->Keyboard;
        if (keyboardVar)
        {
            return keyboardVar->IsKeyDown (codeArg);
        }
        return false;
    }

    bool IsKeyToggled(int codeArg)
    {
        GPtr<GFxKeyboardState> keyboardVar = this->Keyboard;
        if (keyboardVar)
        {
            return keyboardVar->IsKeyToggled (codeArg);
        }
        return false;
    }

// FUNCTION: 0x00937A90
    void CleanupListeners()
    {
        for (int iVar = (int)ListenerWeakRefs.size() - 1; iVar >= 0; iVar--)
        {
            if (ListenerWeakRefs[iVar] == NULL)
            {
                Listeners.remove(iVar);
                ListenerWeakRefs.remove(iVar);
            }
        }
    }

    void AddListener(GRefCountBaseImpl *refArg, GASObjectInterface* listenerArg)
    {
        CleanupListeners();

        for (UPInt iVar = 0, nVar = Listeners.size(); iVar < nVar; iVar++)
        {
            if (Listeners[iVar] == listenerArg)
            {

                return;
            }
        }

        Listeners.push_back(listenerArg);
        ListenerWeakRefs.push_back(refArg);
    }

// FUNCTION: 0x00937C70
    void RemoveListener(GRefCountBaseImpl *refArg, GASObjectInterface* listenerArg)
    {
        GUNUSED(refArg);

        CleanupListeners();

        for (int iVar = (int)Listeners.size() - 1; iVar >= 0; iVar--)
        {
            if (Listeners[iVar] == listenerArg)
            {
                Listeners.remove(iVar);
                ListenerWeakRefs.remove(iVar);
            }
        }
    }

    bool GetMember(GASEnvironment* envArg, const GASString& nameArg, GASValue* valArg)
    {
        if (envArg && (nameArg == envArg->GetBuiltin(GASBuiltin__listeners)))
        {

            GPtr<GASObject> objVar = envArg->OperatorNew(envArg->GetBuiltin(GASBuiltin_Array));
            if (objVar)
            {
                GASArrayObject* arrObjVar = static_cast<GASArrayObject*>(objVar.GetPtr());

                UPInt iVar;
                UPInt nVar = Listeners.size();
                for (iVar = 0; iVar < nVar; iVar++)
                {
                    GPtr<GRefCountBaseImpl> listernerRefVar = ListenerWeakRefs[iVar];

                    if (listernerRefVar)
                    {
                        GASObjectInterface* listenerVar = Listeners[iVar];
                        GASValue vVar;
                        if (!listenerVar->IsASCharacter())
                        {
                            GASObject* objVar = static_cast<GASObject*>(listenerVar);
                            vVar.SetAsObject(objVar);
                        }
                        else
                        {
                            vVar.SetAsCharacter(listenerVar->ToASCharacter());
                        }
                        arrObjVar->PushBack(vVar);
                    }
                }

            }
            valArg->SetAsObject(objVar);
        }
        return GASObject::GetMember(envArg, nameArg, valArg);
    }

    inline int GetLastKeyCode() const { return LastKeyCode; }
    inline int GetLastAsciiCode() const { return LastAsciiCode; }
    inline UInt32 GetLastWcharCode() const { return LastWcharCode; }

    static void KeyAddListener(const GASFnCall& fn);
    static void KeyGetAscii(const GASFnCall& fn);
    static void KeyGetCode(const GASFnCall& fn);
    static void KeyIsDown(const GASFnCall& fn);
    static void KeyIsToggled(const GASFnCall& fn);
    static void KeyRemoveListener(const GASFnCall& fn);

    static GASObject* CreateGlobalObject(GASStringContext *psc, GFxMovieRoot* root);
};

// FUNCTION: 0x00937D70
void GASKeyAsObject::KeyAddListener(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyAddListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject* listenerObjVar = fnArg.Arg(0).IsObject() ? fnArg.Arg(0).ToObject(fnArg.Env) : 0;
    GFxASCharacter* listenerCharVar = fnArg.Arg(0).ToASCharacter(fnArg.Env);
    GASObjectInterface* listenerVar;
    GRefCountBaseImpl* listenerRefVar;

    if (listenerObjVar)
    {
        listenerVar = listenerObjVar;
        listenerRefVar = listenerObjVar;
    }
    else
    {
        listenerVar = listenerCharVar;
        listenerRefVar = listenerCharVar;
    }

    if (listenerVar == NULL)
    {
        fnArg.Env->LogScriptError("Error: KeyAddListener passed a NULL object; ignored\n");
        return;
    }

    GASKeyAsObject* koVar = (GASKeyAsObject*)fnArg.ThisPtr;
    GASSERT(koVar);

    koVar->AddListener(listenerRefVar, listenerVar);
}

// FUNCTION: 0x009305A0
void GASKeyAsObject::KeyGetAscii(const GASFnCall& fnArg)
{
    GASKeyAsObject* koVar = (GASKeyAsObject*)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetInt(koVar->GetLastAsciiCode());
}

// FUNCTION: 0x009305D0
void GASKeyAsObject::KeyGetCode(const GASFnCall& fnArg)
{
    GASKeyAsObject* koVar = (GASKeyAsObject*)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetInt(koVar->GetLastKeyCode());
}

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

// FUNCTION: 0x00937E20
void GASKeyAsObject::KeyRemoveListener(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyRemoveListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject* listenerObjVar = fnArg.Arg(0).IsObject() ? fnArg.Arg(0).ToObject(fnArg.Env) : 0;
    GFxASCharacter* listenerCharVar = fnArg.Arg(0).ToASCharacter(fnArg.Env);
    GASObjectInterface* listenerVar;
    GRefCountBaseImpl* listenerRefVar;

    if (listenerObjVar)
    {
        listenerVar = listenerObjVar;
        listenerRefVar = listenerObjVar;
    }
    else
    {
        listenerVar = listenerCharVar;
        listenerRefVar = listenerCharVar;
    }

    if (listenerVar == NULL)
    {
        fnArg.Env->LogScriptError("Error: KeyRemoveListener passed a NULL object; ignored\n");
        return;
    }

    GASKeyAsObject* koVar = (GASKeyAsObject*)fnArg.ThisPtr;
    GASSERT(koVar);

    koVar->RemoveListener(listenerRefVar, listenerVar);
}

GASObject* GASKeyAsObject::CreateGlobalObject(GASStringContext *scArg, GFxMovieRoot* rootArg)
{

    GPtr<GFxKeyboardState> keyboardVar = rootArg->pKeyboardState;
    GASKeyAsObject* keyObjVar = new GASKeyAsObject (keyboardVar);

#define KEY_CONST(kname, key) keyObjVar->SetConstMemberRaw(scArg, #kname, GFxKey::key)
    KEY_CONST(BACKSPACE, Backspace);
    KEY_CONST(CAPSLOCK, CapsLock);
    KEY_CONST(CONTROL, Control);
    KEY_CONST(DELETEKEY, Delete);
    KEY_CONST(DOWN, Down);
    KEY_CONST(END, End);
    KEY_CONST(ENTER, Return);
    KEY_CONST(ESCAPE, Escape);
    KEY_CONST(HOME, Home);
    KEY_CONST(INSERT, Insert);
    KEY_CONST(LEFT, Left);
    KEY_CONST(PGDN, PageDown);
    KEY_CONST(PGUP, PageUp);
    KEY_CONST(RIGHT, Right);
    KEY_CONST(SHIFT, Shift);
    KEY_CONST(SPACE, Space);
    KEY_CONST(TAB, Tab);
    KEY_CONST(UP, Up);

    keyObjVar->SetConstMemberRaw(scArg, "addListener", &GASKeyAsObject::KeyAddListener);
    keyObjVar->SetConstMemberRaw(scArg, "getAscii", &GASKeyAsObject::KeyGetAscii);
    keyObjVar->SetConstMemberRaw(scArg, "getCode", &GASKeyAsObject::KeyGetCode);
    keyObjVar->SetConstMemberRaw(scArg, "isDown", &GASKeyAsObject::KeyIsDown);
    keyObjVar->SetConstMemberRaw(scArg, "isToggled", &GASKeyAsObject::KeyIsToggled);
    keyObjVar->SetConstMemberRaw(scArg, "removeListener", &GASKeyAsObject::KeyRemoveListener);

    keyboardVar->AddListener (keyObjVar->GetDelegateListener());

    return keyObjVar;
}

static void GAS_GlobalTrace(const GASFnCall& fnArg)
{
    GASSERT(fnArg.NArgs >= 1);

    GASObjectInterface* iobjVar = fnArg.Arg(0).ToObjectInterface(fnArg.Env);
    if (iobjVar)
    {
        GASValue methodVar;
        if (iobjVar->GetMemberRaw(fnArg.Env->GetSC(),
        fnArg.Env->GetBuiltin(GASBuiltin_toString), &methodVar) &&
        methodVar.IsFunction())
        {
            GASValue resultVar;
            GAS_Invoke0(methodVar, &resultVar, iobjVar, fnArg.Env);

            GASString traceStrVar(resultVar.ToString(fnArg.Env));
            fnArg.LogScriptMessage("%s\n", traceStrVar.ToCStr());
            return;
        }
    }

    GASString arg0Var = fnArg.Arg(0).ToString(fnArg.Env);
    char buffStrVar[2048];
    if (arg0Var.GetSize() < sizeof(buffStrVar))
    {

        gfc_strncpy(buffStrVar, sizeof(buffStrVar), arg0Var.ToCStr(), arg0Var.GetSize() + 1);
        for (char* pVar = buffStrVar; *pVar != 0; ++pVar)
        {
            if (*pVar == '\r')
            *pVar = '\n';
        }
        fnArg.LogScriptMessage("%s\n", buffStrVar);
    }
    else
    fnArg.LogScriptMessage("%s\n", arg0Var.ToCStr());
}

static void GAS_GlobalParseInt(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {

        return;
    }

    int radixVar = 10;
    GASString strVar(fnArg.Arg(0).ToString(fnArg.Env));
    UInt lenVar = strVar.GetSize();
    UInt offsetVar = 0;

    if (fnArg.NArgs >= 2)
    {
        radixVar = fnArg.Arg(1).ToInt32(fnArg.Env);
        if ((radixVar < 2) || (radixVar > 36))
        {

            fnArg.Result->SetNumber(GASNumberUtil::NaN());
            return;
        }
    }
    else
    {

        if (lenVar > 1)
        {
            if (strVar[offsetVar] == '0')
            {
                offsetVar++;
                radixVar = 8;
                if (lenVar > offsetVar)
                {
                    if ((strVar[offsetVar] == 'x') || (strVar[offsetVar] == 'X'))
                    {
                        radixVar = 16;
                        offsetVar++;
                    }
                }
            }
        }
    }

    const char* startVar = strVar.ToCStr() + offsetVar;
    char * stopVar = 0;
    long resultVar = strtol(strVar.ToCStr() + offsetVar, &stopVar, radixVar);

    if (startVar != stopVar || radixVar == 8)
    fnArg.Result->SetInt(resultVar);
    else
    fnArg.Result->SetNumber(GASNumberUtil::NaN());
}

static void GAS_GlobalParseFloat(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    return;

    GASString sa0Var(fnArg.Arg(0).ToString(fnArg.Env));
    const char* startVar = sa0Var.ToCStr();
    char * stopVar = 0;
    GASNumber resultVar = (GASNumber)strtod(sa0Var.ToCStr(), &stopVar);

    fnArg.Result->SetNumber((startVar != stopVar) ? resultVar : GASNumberUtil::NaN());
}

static void GAS_GlobalIfFrameLoaded(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    return;

    fnArg.Result->SetBool(false);

    GFxSprite* spriteVar = NULL;
    if (fnArg.ThisPtr == NULL)
    spriteVar = (GFxSprite*) fnArg.Env->GetTarget();
    else if (fnArg.ThisPtr->IsSprite())
    spriteVar = (GFxSprite*) fnArg.ThisPtr;

    if (spriteVar)
    {

        SInt frameVar = fnArg.Arg(0).ToInt32(fnArg.Env);
        if (frameVar < (SInt)spriteVar->GetLoadingFrame())
        fnArg.Result->SetBool(true);
    }
}

// FUNCTION: 0x00930870
static void GAS_GlobalIsNaN(const GASFnCall& fnArg)
{

    if (fnArg.NArgs < 1)
    fnArg.Result->SetBool(true);
    else
    fnArg.Result->SetBool(GASNumberUtil::IsNaN(fnArg.Arg(0).ToNumber(fnArg.Env)));
}

// FUNCTION: 0x009308E0
static void GAS_GlobalIsFinite(const GASFnCall& fnArg)
{

    if (fnArg.NArgs < 1)
    fnArg.Result->SetBool(false);
    else
    {
        GASNumber valVar = fnArg.Arg(0).ToNumber(fnArg.Env);

        if (GASNumberUtil::IsNaN(valVar) ||
        GASNumberUtil::IsNEGATIVE_INFINITY(valVar) ||
        GASNumberUtil::IsPOSITIVE_INFINITY(valVar))
        fnArg.Result->SetBool(false);
        else
        fnArg.Result->SetBool(true);
    }
}

static void GAS_GlobalASSetPropFlags(const GASFnCall& fnArg)
{
    UInt versionVar = fnArg.Env->GetVersion();

    GASSERT(fnArg.NArgs == 3 || fnArg.NArgs == 4);
    GASSERT((versionVar == 5) ? (fnArg.NArgs == 3) : true);

    GASObjectInterface* const obj = fnArg.Arg(0).ToObjectInterface(fnArg.Env);
    if (!obj)
    return;

    const GASValue& arg1Var = fnArg.Arg(1);
    GPtr<GASArrayObject> ropsVar;

    if (arg1Var.IsString ())
    {

        ropsVar = GASStringProto::StringSplit(fnArg.Env, arg1Var.ToString(fnArg.Env), ",");
    }
    else if (arg1Var.IsObject ())
    {
        GASObject* _propsVar = fnArg.Arg(1).ToObject();
        if (_propsVar == NULL)
        {
            GASSERT(fnArg.Arg(1).GetType() == GASValue::NULLTYPE);
        }
        else if (_propsVar->GetObjectType () == GASObject::Object_Array)
        ropsVar = static_cast<GASArrayObject*>(_propsVar);
        else if (_propsVar->GetObjectType () == GASObject::Object_String)
        ropsVar = GASStringProto::StringSplit(fnArg.Env, arg1Var.ToString(fnArg.Env), ",");
        else
        return;
    }
    else if (!arg1Var.IsNull ())
    return;

    UByte setTrueVar = (UByte) (fnArg.Arg(2).ToInt32(fnArg.Env) & GASPropFlags::PropFlag_Mask);

    UByte setFalseVar = (UByte) ((fnArg.NArgs == 3 ?
    (versionVar == 5 ? ~0 : 0) : fnArg.Arg(3).ToUInt32(fnArg.Env))
    & GASPropFlags::PropFlag_Mask);

    GASStringContext* scVar = fnArg.Env->GetSC();

    if (!ropsVar)
    {

        struct MemberVisitor : GASObjectInterface::MemberVisitor
        {
            GASObjectInterface* obj;
            GASStringContext* pSC;
            UByte SetTrue, SetFalse;

            MemberVisitor(GASStringContext* scArg, GASObjectInterface* _objArg, UByte setTrueArg, UByte setFalseArg)
            : obj(_objArg), pSC(scArg), SetTrue(setTrueArg), SetFalse(setFalseArg) {}

            virtual void Visit(const GASString& nameArg, const GASValue&, UByte flagsArg)
            {
                GASPropFlags flVar(flagsArg);
                flVar.SetFlags(SetTrue, SetFalse);
                obj->SetMemberFlags (pSC, nameArg, flVar.Flags);
            }
        } visitorVar (scVar, obj, setTrueVar, setFalseVar);

        obj->VisitMembers(scVar, &visitorVar, GASObject::VisitMember_DontEnum);
    }
    else
    {
        for (int iVar = 0, nVar = ropsVar->GetSize(); iVar < nVar; ++iVar)
        {
            const GASValue* elemVar = ropsVar->GetElementPtr(iVar);
            if (elemVar == 0)
            continue;

            GASString keyVar = elemVar->ToString(fnArg.Env);
            GASMember memberVar;
            if (obj->FindMember(scVar, keyVar, &memberVar))
            {
                GASPropFlags flVar = memberVar.GetMemberFlags();
                flVar.SetFlags(setTrueVar, setFalseVar);

                obj->SetMemberFlags(scVar, keyVar, flVar.Flags);
            }
        }
    }
}

// FUNCTION: 0x00932040
static void GAS_ASnativeMouseButtonStates(const GASFnCall& fnArg)
{
    if (fnArg.NArgs >= 1)
    {
        UInt maskVar = fnArg.Arg(0).ToUInt32(fnArg.Env);
        fnArg.Result->SetBool((fnArg.Env->GetMovieRoot()->GetMouseState(0)->GetButtonsState() & maskVar) == maskVar);
    }
}

static void GAS_GlobalASnative(const GASFnCall& fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.NArgs >= 2)
    {
        UInt classIdVar = (UInt)fnArg.Arg(0).ToUInt32(fnArg.Env);
        UInt funcIdVar = (UInt)fnArg.Arg(1).ToUInt32(fnArg.Env);
        if (classIdVar == 800 && funcIdVar == 2)
        {
            GPtr<GASFunctionObject> funcVar = *new GASCFunctionObject(GAS_ASnativeMouseButtonStates);
            fnArg.Result->SetAsFunction(GASFunctionRef(funcVar));
        }
    }
}

// FUNCTION: 0x009309B0
void GASGlobalContext::EscapeWithMask(const char* srcArg, UPInt lengthArg, GFxString* escapedStrArg, const UInt* escapeMaskArg)
{
    GASSERT(escapedStrArg);

    char bufVar[100];
    char* bufPtrVar = bufVar;
    char* const endpVar = bufPtrVar + sizeof (bufVar) - 1;

    for (UInt iVar = 0; iVar < lengthArg; ++iVar)
    {
        int chVar = (unsigned char)srcArg[iVar];
        if (bufPtrVar + 4 >= endpVar)
        {

            *bufPtrVar = '\0';
            *escapedStrArg += bufVar;
            bufPtrVar = bufVar;
        }
        if (chVar < 128 && (escapeMaskArg[chVar/32]&(1u<<(chVar%32))))
        {
            *bufPtrVar++ = char(chVar);
        }
        else
        {
            *bufPtrVar++ = '%';
            *bufPtrVar++ = char(chVar/16 + ((chVar/16 <= 9) ? '0' : 'A'-10));
            *bufPtrVar++ = char(chVar%16 + ((chVar%16 <= 9) ? '0' : 'A'-10));
        }
    }

    *bufPtrVar = '\0';
    *escapedStrArg += bufVar;
}

void GASGlobalContext::Escape(const char* srcArg, UPInt lengthArg, GFxString* escapedStrArg)
{

    static const UInt mask[] = { 0x00000000, 0x03FF0000, 0x07FFFFFE, 0x07FFFFFE };
    EscapeWithMask(srcArg, lengthArg, escapedStrArg, mask);
}

void GASGlobalContext::EscapePath(const char* srcArg, UPInt lengthArg, GFxString* escapedStrArg)
{

    static const UInt mask[] = { 0x00000000, 0x07FFC000, 0x17FFFFFE, 0x07FFFFFE };
    EscapeWithMask(srcArg, lengthArg, escapedStrArg, mask);
}

// FUNCTION: 0x00930B10
void GASGlobalContext::Unescape(const char* srcArg, UPInt lengthArg, GFxString* unescapedStrArg)
{
    GASSERT(unescapedStrArg);

    char bufVar[100];
    const char* const endcstrVar = srcArg + lengthArg;
    char* bufPtrVar = bufVar;
    char* const endpVar = bufPtrVar + sizeof (bufVar) - 1;

    while (srcArg < endcstrVar)
    {
        int chVar = (unsigned char) *srcArg++;
        if (bufPtrVar + 1 >= endpVar)
        {

            *bufPtrVar = '\0';
            *unescapedStrArg += bufVar;
            bufPtrVar = bufVar;
        }
        if (chVar == '%')
        {
            int fdVar = toupper((unsigned char)*srcArg++);
            int sdVar = toupper((unsigned char)*srcArg++);
            fdVar = (fdVar - '0' > 9) ? fdVar - 'A' + 10 : fdVar - '0';
            sdVar = (sdVar - '0' > 9) ? sdVar - 'A' + 10 : sdVar - '0';
            if (fdVar < 16 && sdVar < 16)
            {
                *bufPtrVar++ = char(fdVar*16 + sdVar);
            }
        }
        else
        {
            *bufPtrVar++ = char(chVar);
        }
    }

    *bufPtrVar = '\0';
    *unescapedStrArg += bufVar;
}

static void GAS_GlobalEscape(const GASFnCall& fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.NArgs == 1)
    {
        GASString strVar(fnArg.Arg(0).ToString(fnArg.Env));
        GFxString escapedStrVar;
        GASGlobalContext::Escape(strVar.ToCStr(), strVar.GetSize(), &escapedStrVar);
        fnArg.Result->SetString(fnArg.Env->CreateString(escapedStrVar));
    }
}

static void GAS_GlobalUnescape(const GASFnCall& fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.NArgs == 1)
    {
        GASString strVar(fnArg.Arg(0).ToString(fnArg.Env));
        GFxString unescapedStrVar;
        GASGlobalContext::Unescape(strVar.ToCStr(), strVar.GetSize(), &unescapedStrVar);
        fnArg.Result->SetString(fnArg.Env->CreateString(unescapedStrVar));
    }
}

static void GAS_GlobalEscapeSpecialHTML(const GASFnCall& fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.NArgs == 1)
    {
        GASString strVar(fnArg.Arg(0).ToString(fnArg.Env));
        GFxString escapedStrVar;
        GFxString::EscapeSpecialHTML(strVar.ToCStr(), strVar.GetLength(), &escapedStrVar);
        fnArg.Result->SetString(fnArg.Env->CreateString(escapedStrVar));
    }
}

static void GAS_GlobalUnescapeSpecialHTML(const GASFnCall& fnArg)
{
    fnArg.Result->SetUndefined();
    if (fnArg.NArgs == 1)
    {
        GASString strVar(fnArg.Arg(0).ToString(fnArg.Env));
        GFxString unescapedStrVar;
        GFxString::UnescapeSpecialHTML(strVar.ToCStr(), strVar.GetLength(), &unescapedStrVar);
        fnArg.Result->SetString(fnArg.Env->CreateString(unescapedStrVar));
    }
}

static void GAS_GlobalUpdateAfterEvent(const GASFnCall& fnArg)
{
    GUNUSED(fnArg);

}

#ifndef GFC_NO_IME_SUPPORT
static void GAS_GlobalIMECommand(const GASFnCall& fnArg)
{
    if (fnArg.NArgs >= 2)
    {
        GFxASCharacter* const originalTargetVar = fnArg.Env->GetTarget();
        GFxMovieRoot* rootVar = originalTargetVar->GetMovieRoot();
        GPtr<GFxIMEManager> imeMgrVar = rootVar->GetIMEManager();
        if (imeMgrVar)
        {
            imeMgrVar->IMECommand(rootVar, fnArg.Arg(0).ToString(fnArg.Env).ToCStr(), fnArg.Arg(1).ToString(fnArg.Env).ToCStr());
        }
    }
}

static void GAS_SetIMECandidateListStyle(const GASFnCall& fnArg)
{

    if (fnArg.NArgs >= 1)
    {
        GFxASCharacter* const originalTargetVar = fnArg.Env->GetTarget();
        GFxMovieRoot* rootVar = originalTargetVar->GetMovieRoot();
        GPtr<GFxIMEManager> imeMgrVar = rootVar->GetIMEManager();
        if (imeMgrVar)
        {
            GPtr<GASObject> objVar = fnArg.Arg(0).ToObject();
            if (objVar)
            {
                GFxIMECandidateListStyle stVar;
                GASValue valVar;
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("textColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetTextColor((UInt32)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("backgroundColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetBackgroundColor((UInt32)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("indexBackgroundColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetIndexBackgroundColor((UInt32)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("selectedTextColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetSelectedTextColor((UInt32)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("selectedTextBackgroundColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetSelectedBackgroundColor((UInt32)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("selectedIndexBackgroundColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetSelectedIndexBackgroundColor((UInt32)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("fontSize"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetFontSize((UInt)nVar);
                }

                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("readingWindowTextColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetReadingWindowTextColor((UInt)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("readingWindowBackgroundColor"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetReadingWindowBackgroundColor((UInt)nVar);
                }
                if (objVar->GetMember(fnArg.Env, fnArg.Env->CreateConstString("readingWindowFontSize"), &valVar))
                {
                    GASNumber nVar = valVar.ToNumber(fnArg.Env);
                    if (!GASNumberUtil::IsNaNOrInfinity(nVar))
                    stVar.SetReadingWindowFontSize((UInt)nVar);
                }
                imeMgrVar->SetCandidateListStyle(stVar);
            }
        }
    }
}

static void GAS_GetIMECandidateListStyle(const GASFnCall& fnArg)
{
    GFxASCharacter* const originalTargetVar = fnArg.Env->GetTarget();
    GFxMovieRoot* rootVar = originalTargetVar->GetMovieRoot();
    GPtr<GFxIMEManager> imeMgrVar = rootVar->GetIMEManager();
    if (imeMgrVar)
    {
        GFxIMECandidateListStyle stVar;
        if (imeMgrVar->GetCandidateListStyle(&stVar))
        {
            GPtr<GASObject> objVar = *new GASObject(fnArg.Env);
            if (stVar.HasTextColor())
            {
                GASNumber cVar = (GASNumber)(stVar.GetTextColor() & 0xFFFFFFu);
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "textColor", GASValue(cVar));
            }
            if (stVar.HasBackgroundColor())
            {
                GASNumber cVar = (GASNumber)(stVar.GetBackgroundColor() & 0xFFFFFFu);
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "backgroundColor", GASValue(cVar));
            }
            if (stVar.HasIndexBackgroundColor())
            {
                GASNumber cVar = (GASNumber)(stVar.GetIndexBackgroundColor() & 0xFFFFFFu);
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "indexBackgroundColor", GASValue(cVar));
            }
            if (stVar.HasSelectedTextColor())
            {
                GASNumber cVar = (GASNumber)(stVar.GetSelectedTextColor() & 0xFFFFFFu);
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "selectedTextColor", GASValue(cVar));
            }
            if (stVar.HasSelectedBackgroundColor())
            {
                GASNumber cVar = (GASNumber)(stVar.GetSelectedBackgroundColor() & 0xFFFFFFu);
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "selectedTextBackgroundColor", GASValue(cVar));
            }
            if (stVar.HasSelectedIndexBackgroundColor())
            {
                GASNumber cVar = (GASNumber)(stVar.GetSelectedIndexBackgroundColor() & 0xFFFFFFu);
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "selectedIndexBackgroundColor", GASValue(cVar));
            }
            if (stVar.HasFontSize())
            {
                GASNumber cVar = (GASNumber)stVar.GetFontSize();
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "fontSize", GASValue(cVar));
            }

            if (stVar.HasReadingWindowTextColor())
            {
                GASNumber cVar = (GASNumber)stVar.GetReadingWindowTextColor();
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "readingWindowTextColor", GASValue(cVar));
            }

            if (stVar.HasReadingWindowBackgroundColor())
            {
                GASNumber cVar = (GASNumber)stVar.GetReadingWindowBackgroundColor();
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "readingWindowBackgroundColor", GASValue(cVar));
            }

            if (stVar.HasReadingWindowFontSize())
            {
                GASNumber cVar = (GASNumber)stVar.GetReadingWindowFontSize();
                objVar->SetConstMemberRaw(fnArg.Env->GetSC(), "readingWindowFontSize", GASValue(cVar));
            }

            fnArg.Result->SetAsObject(objVar);
        }
    }
}
#endif

// FUNCTION: 0x009346C0
GASObject* GASGlobalContext::AddPackage(GASStringContext *scArg, GASObject* parentArg, GASObject* objProtoArg, const char* const ackageNameArg)
{
    char bufVar[256];
    size_t nameSzVar = strlen(ackageNameArg) + 1;
    const char* nameVar = ackageNameArg;
    GPtr<GASObject> arentVar = parentArg;

    while(nameVar)
    {
        const char* pVar = strchr(nameVar, '.');
        size_t szVar;
        if (pVar)
        szVar = pVar++ - nameVar + 1;
        else
        szVar = nameSzVar - (nameVar - ackageNameArg);

        GASSERT(szVar <= sizeof(bufVar));
        if (szVar > sizeof(bufVar))
        szVar = sizeof(bufVar);

        memcpy(bufVar, nameVar, szVar-1);
        bufVar[szVar-1] = '\0';

        nameVar = pVar;

        GASValue kgObjValVar;
        GPtr<GASObject> kgObjVar;
        GASString memberNameVar(scArg->CreateString(bufVar));

        if (arentVar->GetMemberRaw(scArg, memberNameVar, &kgObjValVar))
        {
            kgObjVar = kgObjValVar.ToObject();
        }
        else
        {
            kgObjVar = *new GASObject(scArg, objProtoArg);
            arentVar->SetMemberRaw(scArg, memberNameVar, GASValue(kgObjVar));
        }
        arentVar = kgObjVar;
    }
    return arentVar;
}

class GASGlobalObject : public GASObject
{
    GASGlobalContext* pGC;
    public:
    GASGlobalObject(GASGlobalContext* gcArg) : pGC(gcArg) {}

    virtual bool GetMember(GASEnvironment *envArg, const GASString& nameArg, GASValue* valArg)
    {
        if (nameArg == envArg->GetSC()->GetBuiltin(GASBuiltin_gfxExtensions))
        {
            if (pGC->GFxExtensions.IsDefined())
            {
                valArg->SetBool(pGC->GFxExtensions.IsTrue());
                return true;
            }
            else
            valArg->SetUndefined();
            return false;
        }
        return GASObject::GetMember(envArg, nameArg, valArg);
    }
    virtual bool SetMember(GASEnvironment *envArg, const GASString& nameArg, const GASValue& valArg, const GASPropFlags& flagsArg = GASPropFlags())
    {
        if (nameArg == envArg->GetSC()->GetBuiltin(GASBuiltin_gfxExtensions))
        {
            pGC->GFxExtensions = valArg.ToBool(envArg);
            if (pGC->GFxExtensions.IsTrue())
            {
                SetConstMemberRaw(envArg->GetSC(), "gfxVersion", GASValue(pGC->CreateConstString(GFC_FX_VERSION_STRING)));
            }
            else
            {
                DeleteMember(envArg->GetSC(), pGC->CreateConstString("gfxVersion"));
            }
            return GASObject::SetMember(envArg, nameArg, GASValue(GASValue::UNSET), flagsArg);
        }
        else if (pGC->GFxExtensions.IsTrue())
        {
            if (nameArg == envArg->GetSC()->GetBuiltin(GASBuiltin_noInvisibleAdvance))
            {
                GFxMovieRoot* rootVar = envArg->GetMovieRoot();
                if (rootVar)
                rootVar->SetNoInvisibleAdvanceFlag(valArg.ToBool(envArg));
            }
        }
        return GASObject::SetMember(envArg, nameArg, valArg, flagsArg);
    }
};

GASGlobalContext::GASGlobalContext(GFxMovieRoot* pRootArg)
{

    GASStringContext scVar(this, 8);

    pGlobal = *new GASGlobalObject(this);

    GASFunctionRef objCtorVar (*new GASObjectCtorFunction(&scVar));
    GASFunctionRef arrayCtorVar (*new GASArrayCtorFunction(&scVar));
    GASFunctionRef stringCtorVar (*new GASStringCtorFunction(&scVar));
    GASFunctionRef numberCtorVar (*new GASNumberCtorFunction(&scVar));
    GASFunctionRef boolCtorVar (*new GASBooleanCtorFunction(&scVar));
    GASFunctionRef movieClipCtorVar (*new GASCFunctionObject(GASMovieClipProto::GlobalCtor));
    GASFunctionRef functionCtorVar (*new GASFunctionCtorFunction(&scVar));
    GASFunctionRef soundCtorVar (*new GASCFunctionObject(GASSoundProto::GlobalCtor));
    GASFunctionRef buttonCtorVar (*new GASCFunctionObject(GASButtonProto::GlobalCtor));
    GASFunctionRef textFieldCtorVar (*new GASCFunctionObject(GASTextFieldProto::GlobalCtor));
    GASFunctionRef colorCtorVar (*new GASCFunctionObject(GASColorProto::GlobalCtor));
#ifndef GFC_NO_FXPLAYER_AS_TRANSFORM
    GASFunctionRef transformCtorVar (*new GASCFunctionObject(GASTransformProto::GlobalCtor));
#endif
#ifndef GFC_NO_FXPLAYER_AS_MATRIX
    GASFunctionRef matrixCtorVar (*new GASCFunctionObject(GASMatrixProto::GlobalCtor));
#endif
#ifndef GFC_NO_FXPLAYER_AS_POINT
    GASFunctionRef ointCtorVar (*new GASPointCtorFunction(&scVar));
#endif
#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
    GASFunctionRef rectangleCtorVar (*new GASCFunctionObject(GASRectangleProto::GlobalCtor));
#endif
#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM
    GASFunctionRef colorTransformCtorVar (*new GASCFunctionObject(GASColorTransformProto::GlobalCtor));
#endif
    GASFunctionRef stageCtorVar (*new GASStageCtorFunction(&scVar, pRootArg));
    GASFunctionRef selectionCtorVar (*new GASSelectionCtorFunction(&scVar));
    GASFunctionRef broadcasterCtorVar (*new GASAsBroadcasterCtorFunction(&scVar));
#ifndef GFC_NO_FXPLAYER_AS_DATE
    GASFunctionRef dateCtorVar (*new GASDateCtorFunction(&scVar));
#endif
    GASFunctionRef mouseCtorVar (*new GASMouseCtorFunction(&scVar, pRootArg));
    GASFunctionRef extIntfCtorVar (*new GASExternalInterfaceCtorFunction(&scVar));
    GASFunctionRef movieClipLdrCtorVar (*new GASMovieClipLoaderCtorFunction(&scVar));
    GASFunctionRef bmpDataCtorVar (*new GASBitmapDataCtorFunction(&scVar));
    GASFunctionRef capabilitiesCtorVar (*new GASCapabilitiesCtorFunction(&scVar));
    GASFunctionRef loadVarsCtorVar (*new GASCFunctionObject(GASLoadVarsProto::GlobalCtor));
    GASFunctionRef textFormatCtorVar (*new GASTextFormatCtorFunction(&scVar));

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
    GASFunctionRef xmlCtor (*new GASCFunctionObject(GASXmlProto::GlobalCtor));
    GASFunctionRef xmlNodeCtor (*new GASCFunctionObject(GASXmlNodeProto::GlobalCtor));
#endif
#endif

    GPtr<GASObject> objProtoVar = *new GASObjectProto(&scVar, objCtorVar);
    GPtr<GASObject> arrayProtoVar = *new GASArrayProto(&scVar, objProtoVar, arrayCtorVar);
    GPtr<GASObject> stringProtoVar = *new GASStringProto(&scVar, objProtoVar, stringCtorVar);
    GPtr<GASObject> numberProtoVar = *new GASNumberProto(&scVar, objProtoVar, numberCtorVar);
    GPtr<GASObject> boolProtoVar = *new GASBooleanProto(&scVar, objProtoVar, boolCtorVar);
    GPtr<GASObject> movieClipProtoVar = *new GASMovieClipProto(&scVar, objProtoVar, movieClipCtorVar);
    GPtr<GASObject> functionProtoVar = *new GASFunctionProto(&scVar, objProtoVar, functionCtorVar);
    GPtr<GASObject> soundProtoVar = *new GASSoundProto(&scVar, objProtoVar, soundCtorVar);
    GPtr<GASObject> buttonProtoVar = *new GASButtonProto(&scVar, objProtoVar, buttonCtorVar);
    GPtr<GASObject> textFieldProtoVar = *new GASTextFieldProto(&scVar, objProtoVar, textFieldCtorVar);
    GPtr<GASObject> colorProtoVar = *new GASColorProto(&scVar, objProtoVar, colorCtorVar);
#ifndef GFC_NO_FXPLAYER_AS_TRANSFORM
    GPtr<GASObject> transformProtoVar = *new GASTransformProto(&scVar, objProtoVar, transformCtorVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_MATRIX
    GPtr<GASObject> matrixProtoVar = *new GASMatrixProto(&scVar, objProtoVar, matrixCtorVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_POINT
    GPtr<GASObject> ointProtoVar = *new GASPointProto(&scVar, objProtoVar, ointCtorVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
    GPtr<GASObject> rectangleProtoVar = *new GASRectangleProto(&scVar, objProtoVar, rectangleCtorVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM
    GPtr<GASObject> colorTransformProtoVar = *new GASColorTransformProto(&scVar, objProtoVar, colorTransformCtorVar);
#endif
    GPtr<GASObject> stageProtoVar = *new GASStageProto(&scVar, objProtoVar, stageCtorVar);
    GPtr<GASObject> broadcasterProtoVar= *new GASAsBroadcasterProto(&scVar, objProtoVar, broadcasterCtorVar);
#ifndef GFC_NO_FXPLAYER_AS_DATE
    GPtr<GASObject> dateProtoVar = *new GASDateProto(&scVar, objProtoVar, dateCtorVar);
#endif
    GPtr<GASObject> mouseProtoVar = *new GASMouseProto(&scVar, objProtoVar, mouseCtorVar);
    GPtr<GASObject> extIntfProtoVar = *new GASExternalInterfaceProto(&scVar, objProtoVar, extIntfCtorVar);
    GPtr<GASObject> movieClipLdrProtoVar = *new GASMovieClipLoaderProto(&scVar, objProtoVar, movieClipLdrCtorVar);
    GPtr<GASObject> bmpDataProtoVar = *new GASBitmapDataProto(&scVar, objProtoVar, bmpDataCtorVar);
    GPtr<GASObject> loadVarsProtoVar = *new GASLoadVarsProto(&scVar, objProtoVar, loadVarsCtorVar);
    GPtr<GASObject> textFormatProtoVar = *new GASTextFormatProto(&scVar, objProtoVar, textFormatCtorVar);

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
    GPtr<GASObject> xmlProto = *new GASXmlProto(&scVar, objProtoVar, xmlCtor);
    GPtr<GASObject> xmlNodeProto = *new GASXmlNodeProto(&scVar, objProtoVar, xmlNodeCtor);
#endif
#endif

    functionCtorVar->Set__proto__(&scVar, functionProtoVar);

    Prototypes.add (GASBuiltin_Object, objProtoVar);
    Prototypes.add (GASBuiltin_Array, arrayProtoVar);
    Prototypes.add (GASBuiltin_String, stringProtoVar);
    Prototypes.add (GASBuiltin_Number, numberProtoVar);
    Prototypes.add (GASBuiltin_Boolean, boolProtoVar);
    Prototypes.add (GASBuiltin_MovieClip, movieClipProtoVar);
    Prototypes.add (GASBuiltin_Function, functionProtoVar);
    Prototypes.add (GASBuiltin_Sound, soundProtoVar);
    Prototypes.add (GASBuiltin_Button, buttonProtoVar);
    Prototypes.add (GASBuiltin_TextField, textFieldProtoVar);
    Prototypes.add (GASBuiltin_Color, colorProtoVar);
#ifndef GFC_NO_FXPLAYER_AS_TRANSFORM
    Prototypes.add (GASBuiltin_Transform, transformProtoVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_MATRIX
    Prototypes.add (GASBuiltin_Matrix, matrixProtoVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_POINT
    Prototypes.add (GASBuiltin_Point, ointProtoVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
    Prototypes.add (GASBuiltin_Rectangle, rectangleProtoVar);
#endif
#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM
    Prototypes.add (GASBuiltin_ColorTransform, colorTransformProtoVar);
#endif
    Prototypes.add (GASBuiltin_Stage, stageProtoVar);
    Prototypes.add (GASBuiltin_AsBroadcaster, broadcasterProtoVar);
#ifndef GFC_NO_FXPLAYER_AS_DATE
    Prototypes.add (GASBuiltin_Date, dateProtoVar);
#endif
    Prototypes.add (GASBuiltin_Mouse, mouseProtoVar);
    Prototypes.add (GASBuiltin_ExternalInterface, extIntfProtoVar);
    Prototypes.add (GASBuiltin_MovieClipLoader, movieClipLdrProtoVar);
    Prototypes.add (GASBuiltin_BitmapData, bmpDataProtoVar);
    Prototypes.add (GASBuiltin_LoadVars, loadVarsProtoVar);
    Prototypes.add (GASBuiltin_TextFormat, textFormatProtoVar);

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
    Prototypes.add (GASBuiltin_XML, xmlProto);
    Prototypes.add (GASBuiltin_XMLNode, xmlNodeProto);
#endif
#endif

    pGlobal->SetConstMemberRaw(&scVar, "trace", GASValue(GAS_GlobalTrace));
    pGlobal->SetConstMemberRaw(&scVar, "parseInt", GASValue(GAS_GlobalParseInt));
    pGlobal->SetConstMemberRaw(&scVar, "parseFloat", GASValue(GAS_GlobalParseFloat));
    pGlobal->SetConstMemberRaw(&scVar, "ifFrameLoaded", GASValue(GAS_GlobalIfFrameLoaded));
    pGlobal->SetConstMemberRaw(&scVar, "isNaN", GASValue(GAS_GlobalIsNaN));
    pGlobal->SetConstMemberRaw(&scVar, "isFinite", GASValue(GAS_GlobalIsFinite));

#ifndef GFC_NO_IME_SUPPORT

    pGlobal->SetConstMemberRaw(&scVar, "imecommand", GASValue(GAS_GlobalIMECommand));
    pGlobal->SetConstMemberRaw(&scVar, "setIMECandidateListStyle", GASValue(GAS_SetIMECandidateListStyle));
    pGlobal->SetConstMemberRaw(&scVar, "getIMECandidateListStyle", GASValue(GAS_GetIMECandidateListStyle));
#endif

    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Object), GASValue(objCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_String), GASValue(stringCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Sound), GASValue(soundCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Array), GASValue(arrayCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Number), GASValue(numberCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Boolean), GASValue(boolCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Function), GASValue(functionCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Color), GASValue(colorCtorVar));

    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_MovieClip), GASValue(movieClipCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Button), GASValue(buttonCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_TextField), GASValue(textFieldCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Stage), GASValue(stageCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Selection), GASValue(selectionCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_AsBroadcaster), GASValue(broadcasterCtorVar));
#ifndef GFC_NO_FXPLAYER_AS_DATE
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Date), GASValue(dateCtorVar));
#endif
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_MovieClipLoader), GASValue(movieClipLdrCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_LoadVars), GASValue(loadVarsCtorVar));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_TextFormat), GASValue(textFormatCtorVar));

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_XML), GASValue(xmlCtor));
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_XMLNode), GASValue(xmlNodeCtor));
#endif
#endif

    pGlobal->SetConstMemberRaw(&scVar, "ASSetPropFlags", GASValue(GAS_GlobalASSetPropFlags));
    pGlobal->SetConstMemberRaw(&scVar, "ASnative", GASValue(GAS_GlobalASnative));

    GPtr<GASObject> mathVar = * GFxAction_CreateMathGlobalObject(&scVar);
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Math), mathVar.GetPtr());
    GPtr<GASObject> keyVar = * GASKeyAsObject::CreateGlobalObject(&scVar, pRootArg);
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Key), keyVar.GetPtr());
    pGlobal->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Mouse), GASValue(mouseCtorVar));

    pGlobal->SetConstMemberRaw(&scVar, "escape", GASValue(GAS_GlobalEscape));
    pGlobal->SetConstMemberRaw(&scVar, "unescape", GASValue(GAS_GlobalUnescape));
    pGlobal->SetConstMemberRaw(&scVar, "escapeSpecialHTML", GASValue(GAS_GlobalEscapeSpecialHTML));
    pGlobal->SetConstMemberRaw(&scVar, "unescapeSpecialHTML", GASValue(GAS_GlobalUnescapeSpecialHTML));
    pGlobal->SetConstMemberRaw(&scVar, "updateAfterEvent", GASValue(GAS_GlobalUpdateAfterEvent));
    pGlobal->SetConstMemberRaw(&scVar, "setInterval", GASValue(GASIntervalTimer::SetInterval));
    pGlobal->SetConstMemberRaw(&scVar, "clearInterval", GASValue(GASIntervalTimer::ClearInterval));
    pGlobal->SetConstMemberRaw(&scVar, "setTimeout", GASValue(GASIntervalTimer::SetTimeout));
    pGlobal->SetConstMemberRaw(&scVar, "clearTimeout", GASValue(GASIntervalTimer::ClearTimeout));

    GPtr<GASObject> flash_geom_packageVar = AddPackage(&scVar, pGlobal, objProtoVar, "flash.geom");
#ifndef GFC_NO_FXPLAYER_AS_TRANSFORM
    flash_geom_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Transform), GASValue(transformCtorVar));
#endif
#ifndef GFC_NO_FXPLAYER_AS_MATRIX
    flash_geom_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Matrix), GASValue(matrixCtorVar));
#endif
#ifndef GFC_NO_FXPLAYER_AS_POINT
    flash_geom_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Point), GASValue(ointCtorVar));
#endif
#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
    flash_geom_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Rectangle), GASValue(rectangleCtorVar));
#endif
#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM
    flash_geom_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_ColorTransform), GASValue(colorTransformCtorVar));
#endif

    GPtr<GASObject> system_packageVar = AddPackage(&scVar, pGlobal, objProtoVar, "System");
    system_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_Capabilities), GASValue(capabilitiesCtorVar));

    GPtr<GASObject> flash_external_packageVar = AddPackage(&scVar, pGlobal, objProtoVar, "flash.external");
    flash_external_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_ExternalInterface), GASValue(extIntfCtorVar));

    GPtr<GASObject> flash_display_packageVar = AddPackage(&scVar, pGlobal, objProtoVar, "flash.display");
    flash_display_packageVar->SetMemberRaw(&scVar, GetBuiltin(GASBuiltin_BitmapData), GASValue(bmpDataCtorVar));

    InitStandardMembers();

    struct MemberVisitor : GASObjectInterface::MemberVisitor
    {
        GPtr<GASObject> obj;
        GASStringContext *psc;

        MemberVisitor (GASStringContext *_pscArg, GASObject* _objArg) : obj(_objArg), psc(_pscArg) {}

        virtual void Visit(const GASString& nameArg, const GASValue& valArg, UByte flagsArg)
        {
            GUNUSED(valArg);
            obj->SetMemberFlags(psc, nameArg, (UByte)(flagsArg| GASPropFlags::PropFlag_DontEnum));

        }
    } visitorVar (&scVar, pGlobal);
    pGlobal->VisitMembers(&scVar, &visitorVar, GASObjectInterface::VisitMember_DontEnum);
}

GASGlobalContext::~GASGlobalContext()
{

}

GASString GASGlobalContext::FindClassName(GASStringContext *scArg, GASObjectInterface* iobjArg)
{
    if (iobjArg)
    {
        GASObject* objVar;
        if (iobjArg->IsASCharacter())
        objVar = static_cast<GFxASCharacter*>(iobjArg)->GetASObject();
        else
        objVar = static_cast<GASObject*>(iobjArg);

        GASObject::MemberHash::const_iterator itVar = pGlobal->Members.begin();

        for (; itVar != pGlobal->Members.end(); ++itVar)
        {
            const GASString& nmVar = itVar->first;
            const GASMember& mVar = itVar->second;
            const GASValue& valVar = mVar.Value;
            if (objVar->IsFunction())
            {
                if (valVar.IsFunction() && valVar.ToFunction().GetObjectPtr() == objVar)
                return nmVar;
            }
            else
            {
                if (valVar.IsObject() && valVar.ToObject() == objVar)
                return nmVar;
                if (valVar.IsFunction())
                {
                    GASFunctionRef fVar = valVar.ToFunction();
                    GASValue rotoValVar;
                    if (fVar->GetMemberRaw(scArg, GetBuiltin(GASBuiltin_prototype), &rotoValVar))
                    {
                        if (rotoValVar.IsObject() && rotoValVar.ToObject() == objVar)
                        return nmVar + ".prototype";
                    }
                }
            }
        }
    }
    return GetBuiltin(GASBuiltin_unknown_);
}

void GASGlobalContext::InitStandardMembers()
{
    GFxASCharacter::InitStandardMembers(this);
}

bool GASGlobalContext::RegisterClass(GASStringContext* scArg, const GASString& classNameArg, const GASFunctionRef& ctorFunctionArg)
{
    RegisteredClasses.set_CaseCheck(classNameArg, ctorFunctionArg, scArg->IsCaseSensitive());
    return true;
}

bool GASGlobalContext::UnregisterClass(GASStringContext* scArg, const GASString& classNameArg)
{
    if (RegisteredClasses.get_CaseCheck(classNameArg, scArg->IsCaseSensitive()) == 0)
    return false;
    RegisteredClasses.remove_CaseCheck(classNameArg, scArg->IsCaseSensitive());
    return true;
}

bool GASGlobalContext::FindRegisteredClass(GASStringContext* scArg, const GASString& classNameArg, GASFunctionRef* ctorFunctionArg)
{

    const GASFunctionRef* ctorVar = RegisteredClasses.get_CaseCheck(classNameArg, scArg->IsCaseSensitive());
    if (ctorVar == 0)
    return false;
    if (ctorFunctionArg)
    *ctorFunctionArg = *ctorVar;
    return true;
}

void GASGlobalContext::UnregisterAllClasses()
{
    RegisteredClasses.resize(0);
}

class GASDoAction : public GASExecuteTag
{
    public:
    GPtr<GASActionBufferData> pBuf;

    void Read(GFxStream* inArg)
    {
        pBuf = *new GASActionBufferData();
        pBuf->Read(inArg);
    }

    virtual void Execute(GFxSprite* mArg)
    {
        if (pBuf && !pBuf->IsNull())
        {
            GPtr<GASActionBuffer> buffVar =
            *new GASActionBuffer(mArg->GetASEnvironment()->GetSC(), pBuf);
            mArg->AddActionBuffer(buffVar.GetPtr());
        }
    }

    virtual void ExecuteWithPriority(GFxSprite* mArg, GFxActionPriority::Priority rioArg)
    {
        if (pBuf && !pBuf->IsNull())
        {
            GPtr<GASActionBuffer> buffVar =
            *new GASActionBuffer(mArg->GetASEnvironment()->GetSC(), pBuf);
            mArg->AddActionBuffer(buffVar.GetPtr(), rioArg);
        }
    }

    virtual bool IsActionTag() const
    {
        return true;
    }
};

class GASDoInitAction : public GASDoAction
{
    GASDoInitAction(const GASDoInitAction&) {}
    GASDoInitAction& operator=(const GASDoInitAction&) { return *this; }
    public:
    GASDoInitAction() {}

    virtual void Execute(GFxSprite* mArg)
    {
        if (pBuf && !pBuf->IsNull())
        {
            GPtr<GASActionBuffer> buffVar = *new GASActionBuffer(mArg->GetASEnvironment()->GetSC(), pBuf);
            mArg->AddActionBuffer(buffVar.GetPtr(), GFxMovieRoot::AP_InitClip);
        }
    }

    virtual bool IsActionTag() const
    {
        return false;
    }
};

void GSTDCALL GFx_DoActionLoader(GFxLoadProcess* pArg, const GFxTagInfo& tagInfoArg)
{
    pArg->LogParse("tag %d: DoActionLoader\n", tagInfoArg.TagType);
    pArg->LogParseAction("-- actions in frame %d\n", pArg->GetLoadingFrame());

    GASSERT(pArg);
    GASSERT(tagInfoArg.TagType == GFxTag_DoAction);

    GASDoAction* daVar = pArg->AllocTag<GASDoAction>();
    daVar->Read(pArg->GetStream());
    pArg->AddExecuteTag(daVar);
}

void GSTDCALL GFx_DoInitActionLoader(GFxLoadProcess* pArg, const GFxTagInfo& tagInfoArg)
{
    GASSERT(tagInfoArg.TagType == GFxTag_DoInitAction);

    int spriteCharacterIdVar = pArg->ReadU16();

    pArg->LogParse("  tag %d: DoInitActionLoader\n", tagInfoArg.TagType);
    pArg->LogParseAction("  -- init actions for sprite %d\n", spriteCharacterIdVar);

    GASDoAction* daVar = pArg->AllocTag<GASDoInitAction>();
    daVar->Read(pArg->GetStream());
    pArg->AddInitAction(GFxResourceId(spriteCharacterIdVar), daVar);
}

GASWithStackEntry::GASWithStackEntry(GASObject* objArg, int endArg)
{
    pObjectOrChar = static_cast<GRefCountBase<GASObject>*>(objArg);
    IsObject = 1;
    BlockEndPc = endArg;
}
GASWithStackEntry::GASWithStackEntry(GFxASCharacter* characterArg, int endArg)
{
    pObjectOrChar = static_cast<GRefCountBase<GFxCharacter>*>(characterArg);
    IsObject = 0;
    BlockEndPc = endArg;
}

GASObject* GASWithStackEntry::GetObject() const
{
    return IsObject ? static_cast<GASObject*>(pObjectOrChar.GetPtr()) : 0;
}
GFxASCharacter* GASWithStackEntry::GetCharacter() const
{
    return IsObject ? 0 : static_cast<GFxASCharacter*>(pObjectOrChar.GetPtr());
}

GASObjectInterface* GASWithStackEntry::GetObjectInterface() const
{
    return IsObject ? (GASObjectInterface*) static_cast<GASObject*>(pObjectOrChar.GetPtr()) :
    (GASObjectInterface*) static_cast<GFxASCharacter*>(pObjectOrChar.GetPtr());
}

// FUNCTION: 0x00936A50
void GASActionBufferData::Read(GFxStream* inArg)
{
    FileName = inArg->GetFileName();

    for (;;)
    {
        UPInt instructionStartVar = Buffer.size();
        UPInt pcVar = Buffer.size();
        UByte actionIdVar = inArg->ReadU8();

        Buffer.push_back(actionIdVar);

        if (actionIdVar & 0x80)
        {

            int lengthVar = inArg->ReadU16();
            Buffer.push_back(UByte(lengthVar & 0x0FF));
            Buffer.push_back(UByte((lengthVar >> 8) & 0x0FF));
            for (int iVar = 0; iVar < lengthVar; iVar++)
            {
                UByte bVar = inArg->ReadU8();
                Buffer.push_back(bVar);
            }
        }

#ifndef GFC_NO_FXPLAYER_VERBOSE_PARSE_ACTION
        if (inArg->IsVerboseParseAction())
        {
            inArg->LogParseAction("%4d\t", (int)pcVar);
            GFxDisasm daVar(inArg->GetLog(), GFxLog::Log_ParseAction);
            daVar.LogDisasm(&Buffer[instructionStartVar]);
        }
#else
        GUNUSED2(instructionStartVar,pcVar);
#endif

        if (actionIdVar == 0)
        {

            break;
        }
    }

    GASSERT(Buffer[Buffer.size()-1] == 0);
}

// FUNCTION: 0x00930C50
void GASEnvironment::SetTarget(GFxASCharacter* targetArg)
{
    Target = targetArg;
    IsInvalidTarget = false;
    StringContext.UpdateVersion(targetArg->GetVersion());
}
// FUNCTION: 0x00930C70
void GASEnvironment::SetInvalidTarget(GFxASCharacter* targetArg)
{
    Target = targetArg;
    IsInvalidTarget = true;
    StringContext.UpdateVersion(targetArg->GetVersion());
}

void GASEnvironment::SetTargetOnConstruct(GFxASCharacter* targetArg)
{
    SetTarget(targetArg);
    StringContext.pContext = targetArg->GetGC();
}

void GASEnvironment::LogScriptError(const char* fmtArg,...) const
{
    va_list argListVar; va_start(argListVar, fmtArg);
    if(pASLogger)
    pASLogger->LogScriptMessageVarg(Log_ScriptError,fmtArg,argListVar);
    else
    GetLog()->LogMessageVarg(Log_ScriptError, fmtArg, argListVar);
    va_end(argListVar);
}

void GASEnvironment::LogScriptWarning(const char* fmtArg,...) const
{
    va_list argListVar; va_start(argListVar, fmtArg);
    if(pASLogger)
    pASLogger->LogScriptMessageVarg(Log_ScriptWarning,fmtArg,argListVar);
    else
    GetLog()->LogMessageVarg(Log_ScriptWarning, fmtArg, argListVar);
    va_end(argListVar);
}

void GASEnvironment::LogScriptMessage(const char* fmtArg,...) const
{
    va_list argListVar; va_start(argListVar, fmtArg);
    if(pASLogger)
    pASLogger->LogScriptMessageVarg(Log_ScriptMessage, fmtArg, argListVar);
    else
    GetLog()->LogMessageVarg(Log_ScriptMessage,fmtArg,argListVar);
    va_end(argListVar);
}

// FUNCTION: 0x0096C750
GASEnvironment::GASEnvironment()
:
Target(0),
IsInvalidTarget(false),
pASLogger(NULL),
unkC0(GASValue::UNSET),
unkD0(0),
unkD4(0)
{
}

// FUNCTION: 0x0096C7F0
GASEnvironment::~GASEnvironment()
{
}

GFxLog* GASEnvironment::GetLog() const
{
    return Target->GetLog();
}

bool GASEnvironment::IsVerboseAction() const
{
    return Target->GetMovieRoot()->VerboseAction;
}

bool GASEnvironment::IsVerboseActionErrors() const
{
    return !Target->GetMovieRoot()->SuppressActionErrors;
}

GFxMovieRoot* GASEnvironment::GetMovieRoot() const
{
    return Target->GetMovieRoot();
}

bool GASEnvironment::GetVariable(const GASString& varnameArg,
GASValue* resultArg,
const GTL::garray<GASWithStackEntry>* withStackArg,
GFxASCharacter **pnewTargetArg,
GASValue* ownerArg,
UInt excludeFlagsArg) const
{

    if (varnameArg.IsNotPath() || !IsPath(varnameArg))
    {
        return GetVariableRaw(varnameArg, resultArg, withStackArg, ownerArg, excludeFlagsArg);
    }
    else
    {
        GASValue ownerVar;
        bool retValVar = FindVariable(varnameArg, resultArg, withStackArg, pnewTargetArg, &ownerVar, false);
        if (ownerVar.IsUndefined())
        {
            if (!(excludeFlagsArg & NoLogOutput))
            LogScriptError("Error: GetVariable failed: can't resolve the path \"%s\"\n", varnameArg.ToCStr());
            return false;
        }
        else
        {
            if (ownerArg) *ownerArg = ownerVar;
            return retValVar;
        }
    }
}

bool GASEnvironment::IsAvailable(const GASString& varnameArg, const GTL::garray<GASWithStackEntry>* withStackArg) const
{

    GFxASCharacter* targetVar = Target;
    GASString athVar(GetBuiltin(GASBuiltin_empty_));
    GASString varVar(GetBuiltin(GASBuiltin_empty_));
    GASValue valVar;
    GASStringContext* scVar = GetSC();

    if (GetVariable(varnameArg, &valVar, withStackArg, NULL, NULL, NoLogOutput))
    return true;

    if (ParsePath(scVar, varnameArg, &athVar, &varVar))
    {
        if ((targetVar = FindTarget(athVar, NoLogOutput))==0)
        return 0;
        return targetVar->GetMemberRaw(scVar, varVar, &valVar);
    }

    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface* objVar = (*withStackArg)[iVar].GetObjectInterface();

            if (objVar && objVar->GetMemberRaw(scVar, varnameArg, &valVar))
            return true;
        }
    }

    if (FindLocal(varnameArg))
    return true;
    if (Target && Target->GetMemberRaw(scVar, varnameArg, &valVar))
    return true;

    if (IsCaseSensitive())
    {
        if (GetBuiltin(GASBuiltin_this) == varnameArg ||
        GetBuiltin(GASBuiltin__root) == varnameArg ||
        GetBuiltin(GASBuiltin__global) == varnameArg)
        return true;
    }
    else
    {
        varnameArg.ResolveLowercase();
        if (GetBuiltin(GASBuiltin_this).CompareBuiltIn_CaseInsensitive_Unchecked(varnameArg) ||
        GetBuiltin(GASBuiltin__root).CompareBuiltIn_CaseInsensitive_Unchecked(varnameArg) ||
        GetBuiltin(GASBuiltin__global).CompareBuiltIn_CaseInsensitive_Unchecked(varnameArg))
        return true;
    }

    if (varnameArg[0] == '_')
    {
        const char* tailVar = 0;
        SInt levelVar = GFxMovieRoot::ParseLevelName(varnameArg.ToCStr(), &tailVar,
        IsCaseSensitive());
        if ((levelVar != -1) && !*tailVar )
        {
            if (Target->GetLevelMovie(levelVar))
            return true;
        }
    }

    GASObject* globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->GetMemberRaw(scVar, varnameArg, &valVar))
    return true;

    return false;
}

bool GASEnvironment::GetVariableRaw(const GASString& varnameArg,
GASValue* resultArg,
const GTL::garray<GASWithStackEntry>* withStackArg,
GASValue* ownerArg,
UInt excludeFlagsArg) const
{

    GASSERT(strchr(varnameArg.ToCStr(), ':') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '/') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '.') == NULL);

    if (!resultArg) return false;

    if (ownerArg)
    *ownerArg = 0;

    if (withStackArg)
    {
        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface* objVar = (*withStackArg)[iVar].GetObjectInterface();

            if (objVar == NULL)
            {

                return false;
            }

            if (objVar && objVar->GetMember(const_cast<GASEnvironment*>(this), varnameArg, resultArg))
            {

                if (ownerArg)
                {

                    if (objVar->IsASCharacter())
                    ownerArg->SetAsCharacter((GFxASCharacter*) objVar);
                    else
                    ownerArg->SetAsObject((GASObject*) objVar);
                }
                return true;
            }
        }
    }

    if (!(excludeFlagsArg & IgnoreLocals))
    {

        if (FindLocal(varnameArg, resultArg))
        {

            return true;
        }
        else if (GetVersion() >= 6)
        {

            if (GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
            {
                GASLocalFrame* pLocFrVar = GetTopLocalFrame(0);
                if (pLocFrVar && pLocFrVar->SuperThis)
                {
                    GASObjectInterface* const iobjVar = pLocFrVar->SuperThis;
                    GPtr<GASObject> superObjVar;
                    GPtr<GASObject> rotoVar = iobjVar->Get__proto__();

                    if (rotoVar)
                    {

                        GASValue thisValVar;
                        GetVariable(GetBuiltin(GASBuiltin_this), &thisValVar, withStackArg);

                        GASFunctionRef __ctor__Var = rotoVar->Get__constructor__(GetSC());

                        superObjVar = *new GASSuperObject(rotoVar->Get__proto__(), thisValVar.ToObjectInterface(this), __ctor__Var);

                        resultArg->SetAsObject(superObjVar);

                        const_cast<GASEnvironment*>(this)->SetLocal(GetBuiltin(GASBuiltin_super), *resultArg);
                        return true;
                    }
                }
            }
        }

        if (GetBuiltin(GASBuiltin_this).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
        {
            resultArg->SetAsCharacter(Target);
            return true;
        }
    }

    if (!Target)
    return false;
    if (Target->GetMemberRaw(GetSC(), varnameArg, resultArg))
    {
        if (ownerArg)
        *ownerArg = Target;
        return true;
    }

    GASObject* globalVar = GetGC()->pGlobal;
    if (!(excludeFlagsArg & IgnoreContainers))
    {

        if (varnameArg.GetLength() > 0 && varnameArg[0] == '_')
        {

            if (IsCaseSensitive())
            {
                if (GetBuiltin(GASBuiltin__root) == varnameArg)
                {
                    resultArg->SetAsCharacter(Target->GetASRootMovie());
                    return true;
                }
                else if (GetBuiltin(GASBuiltin__global) == varnameArg)
                {
                    resultArg->SetAsObject(globalVar);
                    return true;
                }
            }
            else
            {
                if (GetBuiltin(GASBuiltin__root).CompareBuiltIn_CaseInsensitive(varnameArg))
                {
                    resultArg->SetAsCharacter(Target->GetASRootMovie());
                    return true;
                }
                else if (GetBuiltin(GASBuiltin__global).CompareBuiltIn_CaseInsensitive(varnameArg))
                {
                    resultArg->SetAsObject(globalVar);
                    return true;
                }
            }

            const char* tailVar = 0;
            SInt levelVar = GFxMovieRoot::ParseLevelName(varnameArg.ToCStr(), &tailVar,
            IsCaseSensitive());
            if ((levelVar != -1) && !*tailVar)
            {
                GFxASCharacter* lmVar = Target->GetLevelMovie(levelVar);
                resultArg->SetAsCharacter(lmVar);
                return lmVar ? true : false;
            }
        }
    }

    if (globalVar && globalVar->GetMember(const_cast<GASEnvironment*>(this), varnameArg, resultArg))
    {
        if (ownerArg)
        *ownerArg = globalVar;
        return true;
    }

    if (!(excludeFlagsArg & NoLogOutput))
    LogAction("GetVariableRaw(\"%s\") failed, returning UNDEFINED.\n", varnameArg.ToCStr());
    return false;
}

bool GASEnvironment::FindOwnerOfMember(const GASString& varnameArg,
GASValue* resultArg,
const GTL::garray<GASWithStackEntry>* withStackArg) const
{
    GASSERT(strchr(varnameArg.ToCStr(), ':') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '/') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '.') == NULL);

    if (!resultArg) return false;

    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface* objVar = (*withStackArg)[iVar].GetObjectInterface();
            if (objVar && objVar->HasMember(GetSC(), varnameArg, false))
            {

                if (objVar->IsASCharacter())
                resultArg->SetAsCharacter((GFxASCharacter*) objVar);
                else
                resultArg->SetAsObject((GASObject*) objVar);
                return true;
            }
        }
    }

    if (!Target)
    return false;
    if (Target->HasMember(GetSC(), varnameArg, false))
    {
        resultArg->SetAsCharacter(Target);
        return true;
    }

    GASObject* globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->HasMember(GetSC(), varnameArg, false))
    {
        resultArg->SetAsObject(globalVar);
        return true;
    }
    return false;
}

bool GASEnvironment::SetVariable(
const GASString& varnameArg,
const GASValue& valArg,
const GTL::garray<GASWithStackEntry>* withStackArg,
bool doDisplayErrorsArg)
{
    if (IsVerboseAction())
    {
        GASString vsVar(GASValue(valArg).ToDebugString(this));
        LogAction("-------------- %s = %s\n", varnameArg.ToCStr(), vsVar.ToCStr());
    }

    if (varnameArg.IsNotPath() || !IsPath(varnameArg))
    {
        SetVariableRaw(varnameArg, valArg, withStackArg);

        return true;
    }
    else
    {
        GASValue ownerVar;
        GASString varVar(GetBuiltin(GASBuiltin_empty_));
        GASValue curvalVar;
        FindVariable(varnameArg, &curvalVar, withStackArg, 0, &ownerVar, false, &varVar);
        if (!ownerVar.IsUndefined())
        {
            GASObjectInterface* objVar = ownerVar.ToObjectInterface(this);
            GASSERT(objVar);
            if (objVar)
            {
                objVar->SetMember(this, varVar, valArg);
                return true;
            }
        }
        else
        {
            if (doDisplayErrorsArg && IsVerboseActionErrors())
            LogScriptError("Error: SetVariable failed: can't resolve the path \"%s\"\n", varnameArg.ToCStr());
        }
    }
    return false;
}

void GASEnvironment::SetVariableRaw(
const GASString& varnameArg, const GASValue& valArg,
const GTL::garray<GASWithStackEntry>* withStackArg)
{
    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface* objVar = (*withStackArg)[iVar].GetObjectInterface();
            GASValue dummyVar;
            if (objVar && objVar->GetMember(this, varnameArg, &dummyVar))
            {

                objVar->SetMember(this, varnameArg, valArg);
                return;
            }
        }
    }

    GASValue* valueVar = FindLocal(varnameArg);
    if (valueVar)
    {

        *valueVar = valArg;
        return;
    }

    GASSERT(Target);
    Target->SetMember(this, varnameArg, valArg);
}

void GASEnvironment::SetLocal(const GASString& varnameArg, const GASValue& valArg)
{
    if (LocalFrames.size() == 0)
    return;
    if (!LocalFrames[LocalFrames.size()-1])
    return;

    GASValue* valueVar = FindLocal(varnameArg);
    if (!valueVar)
    {
        GASSERT(!varnameArg.IsEmpty());

        AddLocal (varnameArg, valArg);

    }
    else
    {

        *valueVar = valArg;
    }
}

void GASEnvironment::AddLocal(const GASString& varnameArg, const GASValue& valArg)
{
    GASSERT(varnameArg.GetSize() > 0);

    GASSERT(LocalFrames.size() > 0);

    GPtr<GASLocalFrame> frameVar = LocalFrames[LocalFrames.size()-1];
    if (frameVar)
    frameVar->Variables.set_CaseCheck(varnameArg, valArg, IsCaseSensitive());
}

void GASEnvironment::DeclareLocal(const GASString& varnameArg)
{
    if (LocalFrames.size() == 0)
    return;
    if (!LocalFrames[LocalFrames.size()-1])
    return;

    GASValue* valueVar = FindLocal(varnameArg);
    if (!valueVar)
    {

        GASSERT(varnameArg.GetSize() > 0);

        AddLocal(varnameArg, GASValue());
    }
    else
    {

    }
}

// FUNCTION: 0x009348F0
GASValue* GASEnvironment::LocalRegisterPtr(UInt regArg)

{

    if (regArg >= LocalRegister.size())
    {
        LogError("Invalid local register %d, stack only has %d entries\n",
        regArg, (int)LocalRegister.size());

        return &GlobalRegister[0];
    }

    return &LocalRegister[LocalRegister.size() - regArg - 1];
}

const GASValue* GASEnvironment::FindLocal(const GASString& varnameArg) const
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar) return false;
        do {
            const GASValue* trVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive());
            if (trVar)
            return trVar;
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return 0;
}

GASValue* GASEnvironment::FindLocal(const GASString& varnameArg)
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar) return false;
        do {
            GASValue* trVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive());
            if (trVar)
            return trVar;
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return 0;
}

bool GASEnvironment::FindLocal(const GASString& varnameArg, GASValue* valueArg) const
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar) return false;
        do {
            GASValue* resultVar;
            if ((resultVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive())) != NULL)
            {
                if (valueArg)
                *valueArg = *resultVar;
                return true;
            }
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return false;
}

GASLocalFrame* GASEnvironment::GetTopLocalFrame (int offArg) const
{
    if (LocalFrames.size() - offArg > 0)
    {
        return LocalFrames[LocalFrames.size() - offArg - 1];
    }
    return 0;
}

// FUNCTION: 0x00939360
GASLocalFrame* GASEnvironment::CreateNewLocalFrame ()
{
    GPtr<GASLocalFrame> frameVar = *new GASLocalFrame;
    LocalFrames.push_back (frameVar);
    return frameVar;
}

bool GASEnvironment::ParsePath(GASStringContext* scArg, const GASString& varPathArg, GASString* pathArg, GASString* varArg)
{

    int colonIndexVar = -1;
    const char* cstrVar = varPathArg.ToCStr();
    const char* pVar;

    if ((pVar = strchr(cstrVar, ':')) != 0)
    colonIndexVar = int(pVar - cstrVar);
    else
    {
        if ((pVar = strrchr(cstrVar, '.')) != 0)
        colonIndexVar = int(pVar - cstrVar);
        else
        {
            if ((pVar = strrchr(cstrVar, '/')) == 0)
            return false;
        }
    }

    if (colonIndexVar >= 0)
    *varArg = scArg->CreateString(varPathArg.ToCStr() + colonIndexVar + 1);
    else
    *varArg = scArg->GetBuiltin(GASBuiltin_empty_);

    if (colonIndexVar > 0)
    {
        if (varPathArg[colonIndexVar - 1] == '/')
        {

            colonIndexVar--;
        }
    }

    if (colonIndexVar >= 0)
    *pathArg = scArg->CreateString(varPathArg.ToCStr(), colonIndexVar);
    else
    *pathArg = varPathArg;

    return true;
}

bool GASEnvironment::IsPath(const GASString& varPathArg)
{

    GASSERT(varPathArg.IsNotPath() == false);
    if (varPathArg.GetHashFlags() & GASString::Flag_PathCheck)
    return 1;

    const char* strVar = varPathArg.ToCStr();
    if (strchr(strVar, ':') != NULL ||
    strchr(strVar, '/') != NULL ||
    strchr(strVar, '.') != NULL)
    {

        varPathArg.SetPathFlags(GASString::Flag_PathCheck|0);
        return 1;
    }
    else
    {
        varPathArg.SetPathFlags(GASString::Flag_PathCheck|GASString::Flag_IsNotPath);
        return 0;
    }
}

GFxASCharacter* GASEnvironment::FindTargetByValue(const GASValue& valArg)
{
    if (valArg.GetType() == GASValue::OBJECT)
    {

    }
    if (valArg.GetType() == GASValue::CHARACTER)
    {
        return valArg.ToASCharacter(this);
    }
    else if (valArg.GetType() == GASValue::STRING)
    {
        return FindTarget(valArg.ToString(this));
    }
    else
    {
        LogScriptError("Error: Invalid movie clip path; neither string nor object\n");
    }
    return NULL;
}

// FUNCTION: 0x00930D80
static const char* GAS_NextSlashOrDot(const char* wordArg)
{
    for (const char* pVar = wordArg; *pVar; pVar++)
    {
        if (*pVar == '.' && pVar[1] == '.')
        {
            pVar++;
        }
        else if (*pVar == '.' || *pVar == '/')
        {
            return pVar;
        }
    }

    return NULL;
}

class StringTokenizer
{
    const char* Str;
    const char* const EndStr;
    const char* Delimiters;
    GASString Token;

    bool IsDelimiter(int chArg) const
    {
        return strchr(Delimiters, chArg) != 0;
    }

    const char* SkipDelimiters()
    {
        while (Str < EndStr) {
            if (!IsDelimiter(*Str))
            break;
            Str++;
        }
        return Str;
    }

    public:
    StringTokenizer(GASStringContext *scArg, const char* strArg, const char* delimArg) :
    Str(strArg), EndStr(strArg + strlen(strArg)), Delimiters(delimArg), Token(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    StringTokenizer(GASStringContext *scArg, const char* strArg, size_t strSizeArg, const char* delimArg) :
    Str(strArg), EndStr(strArg + strSizeArg), Delimiters(delimArg), Token(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    const char* SetDelimiters(const char* delimArg)
    {
        Delimiters = delimArg;
        return delimArg;
    }
    bool NextToken(char* sepArg)
    {
        if (Str >= EndStr) return false;
        const char* pTokenVar;

        pTokenVar = Str;

        while (Str < EndStr) {
            if (IsDelimiter(*Str))
            break;
            Str++;
        }
        *sepArg = *Str;

        if (pTokenVar != Str && Str <= EndStr)
        {
            size_t lastTokenSizeVar = (size_t)(Str - pTokenVar);
            Token = Token.GetManager()->CreateString(pTokenVar, lastTokenSizeVar);
        }
        else
        {
            Token = Token.GetManager()->CreateEmptyString();
        }

        ++Str;
        return true;
    }

    const GASString& GetToken() const { return Token; }

    StringTokenizer& operator=(const StringTokenizer&) { return *this; }
};

// FUNCTION: 0x00930DB0
static bool GAS_IsRelativePathToken(GASStringContext* scArg, const GASString& athComponentArg)
{

    return (scArg->GetBuiltin(GASBuiltin_dotdot_) == athComponentArg ||
    scArg->GetBuiltin(GASBuiltin__parent).CompareBuiltIn_CaseCheck(athComponentArg, scArg->IsCaseSensitive()));
}

bool GASEnvironment::FindVariable(const GASString& athArg, GASValue* resultArg, const GTL::garray<GASWithStackEntry>* withStackArg,
GFxASCharacter **plastTargetArg,
GASValue* ownerArg, bool onlyTargetsArg, GASString* varNameArg) const
{
    if (athArg.IsEmpty())
    {
        if (resultArg)
        resultArg->SetAsCharacter(Target);
        return true;
    }

    GASValue currentVar;
    bool currentFoundVar = false;
    const char* pVar = athArg.ToCStr();
    size_t lengthVar = athArg.GetSize();
    static const char* onlySlashesDelim = ":/";
    static const char* const regularDelim = ":./";
    const char* delimVar = regularDelim;

    if (ownerArg)
    ownerArg->SetUndefined();
    if (plastTargetArg)
    *plastTargetArg = 0;

    GASSERT(Target);

    if (*pVar == '/')
    {

        currentVar.SetAsCharacter(Target->GetASRootMovie());
        currentFoundVar = true;
        pVar++;
        lengthVar--;
        delimVar = onlySlashesDelim;
        if (ownerArg)
        *ownerArg = currentVar;
    }
    else if (*pVar == '.')
    {
        delimVar = onlySlashesDelim;
    }

    StringTokenizer arserVar(GetSC(), pVar, lengthVar, delimVar);
    char sepVar;

    bool first_tokenVar = true;
    while(arserVar.NextToken(&sepVar))
    {
        const GASString& tokenVar = arserVar.GetToken();

        if (tokenVar.GetSize())
        {
            if (varNameArg)
            {
                *varNameArg = tokenVar;
            }
            GASValue memberVar;
            bool memberFoundVar = false;
            if (currentVar.IsCharacter() || (!currentFoundVar && GAS_IsRelativePathToken(GetSC(), tokenVar)))
            {
                if (!currentFoundVar)
                {

                    if (withStackArg && withStackArg->size() > 0)
                    {
                        GASObjectInterface* objVar = (*withStackArg)[withStackArg->size()-1].GetObjectInterface();
                        if (objVar->IsASCharacter())
                        currentVar.SetAsCharacter(objVar->ToASCharacter());
                    }
                    if (currentVar.IsUndefined())
                    currentVar.SetAsCharacter(Target);
                    currentFoundVar = true;
                }
                GFxASCharacter* mVar = currentVar.ToASCharacter(this)->GetRelativeTarget(tokenVar, first_tokenVar);
                if (mVar)
                {
                    memberVar.SetAsCharacter(mVar);
                    memberFoundVar = true;
                }
            }
            if (!memberFoundVar)
            {
                if (!currentFoundVar)
                {

                    memberFoundVar = GetVariableRaw(tokenVar, &memberVar, withStackArg);
                }
                else
                {
                    if (!currentVar.IsObject() && !currentVar.IsCharacter() && !currentVar.IsFunction())
                    {
                        memberVar.SetUndefined();
                        memberFoundVar = false;
                    }
                    else
                    {
                        GASObjectInterface* iobjVar = currentVar.ToObjectInterface(this);
                        if (iobjVar)
                        {
                            memberFoundVar = iobjVar->GetMember(const_cast<GASEnvironment*>(this), tokenVar, &memberVar);
                            if (!memberFoundVar)
                            {
                                memberVar.SetUndefined();
                                memberFoundVar = false;
                            }
                        }
                    }
                }
            }
            if (ownerArg)
            *ownerArg = currentVar;
            if ((onlyTargetsArg && !memberVar.IsCharacter()) || !memberFoundVar)
            {
                currentVar.SetUndefined();
                currentFoundVar = false;
                if (arserVar.NextToken(&sepVar))
                {
                    if (ownerArg) ownerArg->SetUndefined();
                    if (plastTargetArg) *plastTargetArg = 0;
                    if (varNameArg) *varNameArg = GetBuiltin(GASBuiltin_empty_);
                }
                break;
            }

            currentVar = memberVar;
            currentFoundVar = memberFoundVar;
        }
        if (delimVar == onlySlashesDelim)
        {
            if (sepVar == ':')
            {
                delimVar = arserVar.SetDelimiters(regularDelim);
                if (plastTargetArg && currentVar.IsCharacter())
                {
                    *plastTargetArg = currentVar.ToASCharacter(this);
                }
            }
        }
        else
        {
            if (sepVar == '.')
            {
                if (plastTargetArg && currentVar.IsCharacter())
                {
                    *plastTargetArg = currentVar.ToASCharacter(this);
                }
            }
        }

        if (sepVar == '/')
        {
            delimVar = arserVar.SetDelimiters(onlySlashesDelim);
        }
        first_tokenVar = false;
    }
    if (plastTargetArg && currentVar.IsCharacter())
    {
        *plastTargetArg = currentVar.ToASCharacter(this);
    }
    if (ownerArg && (!ownerArg->IsObject() && !ownerArg->IsCharacter() && !ownerArg->IsFunction()))
    {

        ownerArg->SetUndefined();
    }
    if (!currentFoundVar)
    return false;
    if (resultArg)
    *resultArg = currentVar;
    return true;
}

// FUNCTION: 0x00934930
GFxASCharacter* GASEnvironment::FindTarget(const GASString& athArg, UInt excludeFlagsArg) const
{
    if (athArg.IsEmpty())
    return IsInvalidTarget ? NULL : Target;
    GASSERT(athArg.GetSize() > 0);

    GFxASCharacter* envVar = Target;
    GASSERT(envVar);

    const char* pVar = athArg.ToCStr();
    GASString subpartVar(GetBuiltin(GASBuiltin_empty_));

    if (*pVar == '/')
    {

        envVar = envVar->GetASRootMovie();
        pVar++;
    }
    bool first_callVar = true;
    for (;;)
    {
        const char* nextSlashVar = GAS_NextSlashOrDot(pVar);
        if (nextSlashVar == pVar)
        {
            if (!(excludeFlagsArg & NoLogOutput))
            LogError("Error: invalid path '%s'\n", athArg.ToCStr());
            break;
        }
        else if (nextSlashVar)
        {

            subpartVar = CreateString(pVar, (size_t)(nextSlashVar - pVar));
        }
        else
        {
            subpartVar = CreateString(pVar);
        }

        if (subpartVar.GetSize())
        {

            envVar = envVar->GetRelativeTarget(subpartVar, first_callVar);
        }

        if (envVar == NULL || nextSlashVar == NULL)
        {
            break;
        }

        pVar = nextSlashVar + 1;
        first_callVar = false;
    }
    return envVar;
}

GASObject* GASEnvironment::OperatorNew(const GASFunctionRef& constructorArg, int nargsArg, int argsTopOffArg)
{
    GASValue newObjValVar;

    GASSERT (!constructorArg.IsNull ());

    if (argsTopOffArg < 0) argsTopOffArg = GetTopIndex();

    GPtr<GASObject> newObjVar;

    GASValue rototypeValVar;
    if (!constructorArg->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin_prototype), &rototypeValVar))
    {
        rototypeValVar.SetAsObject(GetPrototype(GASBuiltin_Object));
    }

    newObjVar = *constructorArg->CreateNewObject(this);
    if (newObjVar)
    {

        newObjVar->Set__proto__(GetSC(), rototypeValVar.ToObject());
        newObjVar->Set__constructor__(GetSC(), constructorArg);
    }

    GASValue resultVar;
    GAS_Invoke(constructorArg, &resultVar, newObjVar.GetPtr(), this, nargsArg, argsTopOffArg);
    if (!newObjVar)
    {
        newObjVar = resultVar.ToObject();
        if (newObjVar)
        {
            GASFunctionRef ctorVar = newObjVar->Get_constructor(GetSC());
            if (ctorVar.IsNull() || ctorVar == constructorArg)

            {
                GPtr<GASObject> rototypeVar = rototypeValVar.ToObject();

                newObjVar->Set__proto__(GetSC(), rototypeVar);
                newObjVar->Set__constructor__(GetSC(), constructorArg);
            }
        }
    }

    if (newObjVar)
    {

        if (resultVar.IsPrimitive ())
        newObjVar->SetValue(this, resultVar);
    }

    return newObjVar.GetPtr();
}

GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &classNameArg, int nargsArg, int argsTopOffArg)
{
    GASSERT(classNameArg != "");

    GASObject* globalVar = GetGC()->pGlobal;
    GASValue ctorVar;

    if (globalVar->GetMember(this, classNameArg, &ctorVar))
    {
        if (ctorVar.IsFunction())
        {
            return OperatorNew(ctorVar.ToFunction(), nargsArg, argsTopOffArg);
        }
    }
    return 0;
}

GASFunctionRef GASEnvironment::GetConstructor(GASBuiltinType classNameArg)
{
    GASValue ctorVar;
    if (GetGC()->pGlobal->GetMemberRaw(GetSC(), GetBuiltin(classNameArg), &ctorVar) &&
    ctorVar.IsFunction())
    {
        return ctorVar.ToFunction();
    }
    return 0;
}

void GASEnvironment::ForceReleaseLocalFrames ()
{
    for (UPInt frameIdx = 0; frameIdx < LocalFrames.size(); ++frameIdx)
    {
        if (LocalFrames[frameIdx])
        LocalFrames[frameIdx]->ReleaseFramesForLocalFuncs();
    }
}

GASValue GASEnvironment::PrimitiveToTempObject(int indexArg)
{
    GASBuiltinType ctorNameVar;

    const GASValue& topVar = Top(indexArg);
    switch (topVar.GetType())
    {
        case GASValue::BOOLEAN:
        ctorNameVar = GASBuiltin_Boolean;
        break;
        case GASValue::STRING:
        ctorNameVar = GASBuiltin_String;
        break;
        default:
        if (topVar.IsNumber())
        ctorNameVar = GASBuiltin_Number;
        else
        return GASValue();
    }

    return OperatorNew(GetBuiltin(ctorNameVar), 1, GetTopIndex() - indexArg).GetPtr();
}

bool GASEnvironment::RecursionGuardStart(RecursionType typeArg, const void* trArg, int maxRecursionAllowedArg)
{
    if (int(typeArg) >= int(RecursionGuards.size()))
    {
        RecursionGuards.resize(typeArg + 1);
    }
    RecursionDescr* pVar;
    if ((pVar = RecursionGuards[typeArg].get(trArg)) == NULL)
    {
        RecursionGuards[typeArg].set(trArg, RecursionDescr(maxRecursionAllowedArg));
    }
    else
    {
        if (pVar->CurLevel >= pVar->MaxRecursionLevel)
        {
            return false;
        }
        ++pVar->CurLevel;
    }
    return true;
}

void GASEnvironment::RecursionGuardEnd(RecursionType typeArg, const void* trArg)
{
    GASSERT(int(typeArg) < int(RecursionGuards.size()));
    RecursionDescr* pVar;
    if ((pVar = RecursionGuards[typeArg].get(trArg)) != NULL)
    {
        GASSERT(pVar->CurLevel);
        if (--pVar->CurLevel == 0)
        RecursionGuards[typeArg].remove(trArg);
    }
    else
    GASSERT(0);
}

void GASEnvironment::Reset()
{
    ForceReleaseLocalFrames();

    Stack.Reset();
    UInt iVar;
    for (iVar = 0; iVar < sizeof(GlobalRegister)/sizeof(GlobalRegister[0]); ++iVar)
    {
        GlobalRegister[iVar].SetUndefined();
    }
    LocalRegister.resize(0);
    IsInvalidTarget = false;

    CallStack.Reset();
    RecursionGuards.resize(0);
    LocalFrames.resize(0);
}

GASBuiltinType GFxEventId::GetFunctionNameBuiltinType() const
{

    static GASBuiltinType functionTypes[Event_COUNT] =
    {
        GASBuiltin_INVALID,
        GASBuiltin_onLoad,
        GASBuiltin_onEnterFrame,
        GASBuiltin_onUnload,
        GASBuiltin_onMouseMove,
        GASBuiltin_onMouseDown,
        GASBuiltin_onMouseUp,
        GASBuiltin_onKeyDown,
        GASBuiltin_onKeyUp,
        GASBuiltin_onData,
        GASBuiltin_ainitializea_,
        GASBuiltin_onPress,
        GASBuiltin_onRelease,
        GASBuiltin_onReleaseOutside,
        GASBuiltin_onRollOver,
        GASBuiltin_onRollOut,
        GASBuiltin_onDragOver,
        GASBuiltin_onDragOut,
        GASBuiltin_akeyPressa_,
        GASBuiltin_aconstructa_,

        GASBuiltin_onLoadStart,
        GASBuiltin_onLoadError,
        GASBuiltin_onLoadProgress,
        GASBuiltin_onLoadInit,

        GASBuiltin_onSockClose,
        GASBuiltin_onSockConnect,
        GASBuiltin_onSockData,
        GASBuiltin_onSockXML,

        GASBuiltin_onXMLLoad,
        GASBuiltin_onXMLData,

    };
    GASSERT(GetEventsCount() == 1);
    UInt idxVar;
    if (Id >= Event_Invalid && Id <= Event_LastCombined)
    idxVar = GBitsUtil::BitCount32(Id);
    else
    idxVar = (Id - Event_NextAfterCombined) + 20;
    GASSERT(idxVar > Event_Invalid && idxVar < Event_COUNT);

    if (idxVar > Event_Invalid && idxVar < Event_COUNT)
    return functionTypes[idxVar];
    return GASBuiltin_unknown_;
}

GASString GFxEventId::GetFunctionName(GASStringContext *scArg) const
{
    return scArg->GetBuiltin(GetFunctionNameBuiltinType());
}

// FUNCTION: 0x00930FD0
int GFxEventId::ConvertToButtonKeyCode() const
{
    int kcVar = 0;

    switch (KeyCode)
    {
        case GFxKey::Left: kcVar = 1; break;
        case GFxKey::Right: kcVar = 2; break;
        case GFxKey::Home: kcVar = 3; break;
        case GFxKey::End: kcVar = 4; break;
        case GFxKey::Insert: kcVar = 5; break;
        case GFxKey::Delete: kcVar = 6; break;
        case GFxKey::Backspace: kcVar = 8; break;
        case GFxKey::Return: kcVar = 13; break;
        case GFxKey::Up: kcVar = 14; break;
        case GFxKey::Down: kcVar = 15; break;
        case GFxKey::PageUp: kcVar = 16; break;
        case GFxKey::PageDown: kcVar = 17; break;
        case GFxKey::Tab: kcVar = 18; break;
        case GFxKey::Escape: kcVar = 19; break;
        default:
        if (AsciiCode >= 32)
        kcVar = AsciiCode;
    }
    return kcVar;
}

// FUNCTION: 0x00938F40
GASLocalFrame::~GASLocalFrame()
{
}

void GASLocalFrame::ReleaseFramesForLocalFuncs()
{
    for (GASStringHash<GASValue>::iterator iterVar = Variables.begin (); iterVar != Variables.end (); ++iterVar)
    {

        GASValue& valueVar = iterVar->second;
        if (valueVar.IsFunction ())
        {

            if (LocallyDeclaredFuncs.get(valueVar.V.FunctionValue.GetObjectPtr()) != 0)
            valueVar.V.FunctionValue.SetInternal(true);
        }
    }
    SuperThis = 0;
}

#define COMPILE_DISASM 1

#ifndef COMPILE_DISASM

void GFxDisasm::LogDisasm(const unsigned char* InstructionData)
{
    Log("<no disasm>\n");
}

#else

// FUNCTION: 0x009310B0
void GFxDisasm::LogDisasm(const unsigned char* instructionDataArg)
{
    enum ArgFormatType {
        ARG_NONE = 0,
        ARG_STR,
        ARG_HEX,
        ARG_U8,
        ARG_U16,
        ARG_S16,
        ARG_PUSH_DATA,
        ARG_DECL_DICT,
        ARG_FUNCTION,
        ARG_FUNCTION2
    };
    class GASInstInfo
    {
        public:
        int actionId;
        const char* Instruction;

        ArgFormatType ArgFormat;
    };

    static GASInstInfo InstructionTable[] = {
        { 0x04, "next_frame", ARG_NONE },
        { 0x05, "prev_frame", ARG_NONE },
        { 0x06, "play", ARG_NONE },
        { 0x07, "stop", ARG_NONE },
        { 0x08, "toggle_qlty", ARG_NONE },
        { 0x09, "stop_sounds", ARG_NONE },
        { 0x0A, "add", ARG_NONE },
        { 0x0B, "sub", ARG_NONE },
        { 0x0C, "mul", ARG_NONE },
        { 0x0D, "div", ARG_NONE },
        { 0x0E, "equ", ARG_NONE },
        { 0x0F, "lt", ARG_NONE },
        { 0x10, "and", ARG_NONE },
        { 0x11, "or", ARG_NONE },
        { 0x12, "not", ARG_NONE },
        { 0x13, "str_eq", ARG_NONE },
        { 0x14, "str_len", ARG_NONE },
        { 0x15, "substr", ARG_NONE },
        { 0x17, "pop", ARG_NONE },
        { 0x18, "floor", ARG_NONE },
        { 0x1C, "get_var", ARG_NONE },
        { 0x1D, "set_var", ARG_NONE },
        { 0x20, "set_target2", ARG_NONE },
        { 0x21, "str_cat", ARG_NONE },
        { 0x22, "get_prop", ARG_NONE },
        { 0x23, "set_prop", ARG_NONE },
        { 0x24, "dup_sprite", ARG_NONE },
        { 0x25, "rem_sprite", ARG_NONE },
        { 0x26, "trace", ARG_NONE },
        { 0x27, "start_drag", ARG_NONE },
        { 0x28, "stop_drag", ARG_NONE },
        { 0x29, "str_lt", ARG_NONE },
        { 0x2A, "throw", ARG_NONE },
        { 0x2B, "cast_object", ARG_NONE },
        { 0x2C, "implements", ARG_NONE },
        { 0x30, "random", ARG_NONE },
        { 0x31, "mb_length", ARG_NONE },
        { 0x32, "ord", ARG_NONE },
        { 0x33, "chr", ARG_NONE },
        { 0x34, "get_timer", ARG_NONE },
        { 0x35, "substr_mb", ARG_NONE },
        { 0x36, "ord_mb", ARG_NONE },
        { 0x37, "chr_mb", ARG_NONE },
        { 0x3A, "delete", ARG_NONE },
        { 0x3B, "delete2", ARG_STR },
        { 0x3C, "set_local", ARG_NONE },
        { 0x3D, "call_func", ARG_NONE },
        { 0x3E, "return", ARG_NONE },
        { 0x3F, "mod", ARG_NONE },
        { 0x40, "new", ARG_NONE },
        { 0x41, "decl_local", ARG_NONE },
        { 0x42, "decl_array", ARG_NONE },
        { 0x43, "decl_obj", ARG_NONE },
        { 0x44, "type_of", ARG_NONE },
        { 0x45, "get_target", ARG_NONE },
        { 0x46, "enumerate", ARG_NONE },
        { 0x47, "add_t", ARG_NONE },
        { 0x48, "lt_t", ARG_NONE },
        { 0x49, "eq_t", ARG_NONE },
        { 0x4A, "number", ARG_NONE },
        { 0x4B, "string", ARG_NONE },
        { 0x4C, "dup", ARG_NONE },
        { 0x4D, "swap", ARG_NONE },
        { 0x4E, "get_member", ARG_NONE },
        { 0x4F, "set_member", ARG_NONE },
        { 0x50, "inc", ARG_NONE },
        { 0x51, "dec", ARG_NONE },
        { 0x52, "call_method", ARG_NONE },
        { 0x53, "new_method", ARG_NONE },
        { 0x54, "is_inst_of", ARG_NONE },
        { 0x55, "enum_object", ARG_NONE },
        { 0x60, "bit_and", ARG_NONE },
        { 0x61, "bit_or", ARG_NONE },
        { 0x62, "bit_xor", ARG_NONE },
        { 0x63, "shl", ARG_NONE },
        { 0x64, "asr", ARG_NONE },
        { 0x65, "lsr", ARG_NONE },
        { 0x66, "eq_strict", ARG_NONE },
        { 0x67, "gt_t", ARG_NONE },
        { 0x68, "gt_str", ARG_NONE },
        { 0x69, "extends", ARG_NONE },

        { 0x81, "goto_frame", ARG_U16 },
        { 0x83, "get_url", ARG_STR },
        { 0x87, "store_register", ARG_U8 },
        { 0x88, "decl_dict", ARG_DECL_DICT },
        { 0x8A, "wait_for_frame", ARG_HEX },
        { 0x8B, "set_target", ARG_STR },
        { 0x8C, "goto_frame_lbl", ARG_STR },
        { 0x8D, "wait_for_fr_exp", ARG_HEX },
        { 0x8E, "function2", ARG_FUNCTION2 },
        { 0x8F, "try", ARG_NONE },
        { 0x94, "with", ARG_U16 },
        { 0x96, "push_data", ARG_PUSH_DATA },
        { 0x99, "goto", ARG_S16 },
        { 0x9A, "get_url2", ARG_HEX },
        { 0x9B, "function", ARG_FUNCTION },
        { 0x9D, "branch_if_true", ARG_S16 },
        { 0x9E, "call_frame", ARG_HEX },
        { 0x9F, "goto_frame_exp", ARG_HEX },
        { 0x00, "<end>", ARG_NONE }
    };

    int actionId = instructionDataArg[0];
    GASInstInfo* infoVar = NULL;

    for (int iVar = 0; ; iVar++)
    {
        if (InstructionTable[iVar].actionId == actionId)
        {
            infoVar = &InstructionTable[iVar];
        }

        if (InstructionTable[iVar].actionId == 0)
        {

            break;
        }
    }

    ArgFormatType fmtVar = ARG_HEX;

    if (infoVar == NULL)
    {
        Log("<unknown>[0x%02X]", actionId);
    }
    else
    {
        Log("%-15s", infoVar->Instruction);
        fmtVar = infoVar->ArgFormat;
    }

    if (actionId & 0x80)
    {
        GASSERT(fmtVar != ARG_NONE);

        int lengthVar = instructionDataArg[1] | (instructionDataArg[2] << 8);

        if (fmtVar == ARG_HEX)
        {
            for (int iVar = 0; iVar < lengthVar; iVar++)
            {
                Log(" 0x%02X", instructionDataArg[3 + iVar]);
            }
            Log("\n");
        }
        else if (fmtVar == ARG_STR)
        {
            Log(" \"");
            for (int iVar = 0; iVar < lengthVar; iVar++)
            {
                Log("%c", instructionDataArg[3 + iVar]);
            }
            Log("\"\n");
        }
        else if (fmtVar == ARG_U8)
        {
            int valVar = instructionDataArg[3];
            Log(" %d\n", valVar);
        }
        else if (fmtVar == ARG_U16)
        {
            int valVar = instructionDataArg[3] | (instructionDataArg[4] << 8);
            Log(" %d\n", valVar);
        }
        else if (fmtVar == ARG_S16)
        {
            int valVar = instructionDataArg[3] | (instructionDataArg[4] << 8);
            if (valVar & 0x8000) valVar |= ~0x7FFF;
            Log(" %d\n", valVar);
        }
        else if (fmtVar == ARG_PUSH_DATA)
        {
            Log("\n");
            int iVar = 0;
            while (iVar < lengthVar)
            {
                int typeVar = instructionDataArg[3 + iVar];
                iVar++;
                Log("\t\t");
                if (typeVar == 0)
                {

                    Log("\"");
                    while (instructionDataArg[3 + iVar])
                    {
                        Log("%c", instructionDataArg[3 + iVar]);
                        iVar++;
                    }
                    iVar++;
                    Log("\"\n");
                }
                else if (typeVar == 1)
                {

                    union {
                        Float F;
                        UInt32 I;
                    } uVar;

                    memcpy(&uVar.I, instructionDataArg + 3 + iVar, 4);
                    uVar.I = GByteUtil::LEToSystem(uVar.I);
                    iVar += 4;

                    Log("(Float) %f\n", uVar.F);
                }
                else if (typeVar == 2)
                {
                    Log("NULL\n");
                }
                else if (typeVar == 3)
                {
                    Log("undef\n");
                }
                else if (typeVar == 4)
                {

                    int regVar = instructionDataArg[3 + iVar];
                    iVar++;
                    Log("reg[%d]\n", regVar);
                }
                else if (typeVar == 5)
                {
                    int boolValVar = instructionDataArg[3 + iVar];
                    iVar++;
                    Log("bool(%d)\n", boolValVar);
                }
                else if (typeVar == 6)
                {

#ifdef GFC_NO_DOUBLE
                    union
                    {
                        Float F;
                        UInt32 I;
                    } uVar;

                    SInt sign = (instructionDataArg[3 + iVar + 3] & 0x80) >> 7;
                    SInt expo = ((instructionDataArg[3 + iVar + 3] & 0x7f) << 4) + ((instructionDataArg[3 + iVar + 2] & 0xf0) >> 4);
                    SInt mant = ((instructionDataArg[3 + iVar + 2] & 0x0f) << 19) + (instructionDataArg[3 + iVar + 1] << 11) +
                    (instructionDataArg[3 + iVar + 0] << 3) + ((instructionDataArg[3 + iVar + 7] & 0xf8) >> 5);

                    if (expo == 2047)
                    expo = 255;
                    else if (expo - 1023 > 127)
                    {
                        expo = 255;
                        mant = 0;
                    }
                    else if (expo - 1023 < -126)
                    {
                        expo = 0;
                        mant = 0;
                    }
                    else
                    expo = expo - 1023 + 127;

                    uVar.I = (sign << 31) + (expo << 23) + mant;
                    iVar += 8;

                    Log("(double) %f\n", uVar.F);
#else
                    union {
                        double D;
                        UInt64 I;
                        struct {
                            UInt32 Lo;
                            UInt32 Hi;
                        } Sub;
                    } uVar;
                    GCOMPILER_ASSERT(sizeof(uVar) == sizeof(uVar.I));

                    memcpy(&uVar.Sub.Hi, instructionDataArg + 3 + iVar, 4);
                    memcpy(&uVar.Sub.Lo, instructionDataArg + 3 + iVar + 4, 4);
                    uVar.I = GByteUtil::LEToSystem(uVar.I);
                    iVar += 8;

                    Log("(double) %f\n", uVar.D);
#endif
                }
                else if (typeVar == 7)
                {

                    SInt32 valVar = instructionDataArg[3 + iVar]
                    | (instructionDataArg[3 + iVar + 1] << 8)
                    | (instructionDataArg[3 + iVar + 2] << 16)
                    | (instructionDataArg[3 + iVar + 3] << 24);
                    iVar += 4;
                    Log("(int) %d\n", valVar);
                }
                else if (typeVar == 8)
                {
                    int idVar = instructionDataArg[3 + iVar];
                    iVar++;
                    Log("DictLookup[%d]\n", idVar);
                }
                else if (typeVar == 9)
                {
                    int idVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
                    iVar += 2;
                    Log("DictLookupLg[%d]\n", idVar);
                }
            }
        }
        else if (fmtVar == ARG_DECL_DICT)
        {
            int iVar = 0;
            int countVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            Log(" [%d]\n", countVar);

            for (int ctVar = 0; ctVar < countVar; ctVar++)
            {
                Log("\t\t");

                Log("\"");
                while (instructionDataArg[3 + iVar])
                {

                    if (iVar >= lengthVar)
                    {
                        Log("<disasm error -- length exceeded>\n");
                        break;
                    }

                    Log("%c", instructionDataArg[3 + iVar]);
                    iVar++;
                }
                Log("\"\n");
                iVar++;
            }
        }
        else if (fmtVar == ARG_FUNCTION2)
        {

            int iVar = 0;
            const char* functionNameVar = (const char*) &instructionDataArg[3 + iVar];
            iVar += (int)strlen(functionNameVar) + 1;

            int argCountVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            int regCountVar = instructionDataArg[3 + iVar];
            iVar++;

            Log("\n\t\tname = '%s', ArgCount = %d, RegCount = %d\n",
            functionNameVar, argCountVar, regCountVar);

            UInt16 flagsVar = (instructionDataArg[3 + iVar]) | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            bool reloadGlobalVar = (flagsVar & 0x100) != 0;
            bool reloadParentVar = (flagsVar & 0x80) != 0;
            bool reloadRootVar = (flagsVar & 0x40) != 0;
            bool suppressSuperVar = (flagsVar & 0x20) != 0;
            bool reloadSuperVar = (flagsVar & 0x10) != 0;
            bool suppressArgsVar = (flagsVar & 0x08) != 0;
            bool reloadArgsVar = (flagsVar & 0x04) != 0;
            bool suppressThisVar = (flagsVar & 0x02) != 0;
            bool reloadThisVar = (flagsVar & 0x01) != 0;

            Log("\t\t        pg = %d\n"
            "\t\t        pp = %d\n"
            "\t\t        pr = %d\n"
            "\t\tss = %d, ps = %d\n"
            "\t\tsa = %d, pa = %d\n"
            "\t\tst = %d, pt = %d\n",
            int(reloadGlobalVar),
            int(reloadParentVar),
            int(reloadRootVar),
            int(suppressSuperVar),
            int(reloadSuperVar),
            int(suppressArgsVar),
            int(reloadArgsVar),
            int(suppressThisVar),
            int(reloadThisVar));

            for (int argiVar = 0; argiVar < argCountVar; argiVar++)
            {
                int argRegisterVar = instructionDataArg[3 + iVar];
                iVar++;
                const char* argNameVar = (const char*) &instructionDataArg[3 + iVar];
                iVar += (int)strlen(argNameVar) + 1;

                Log("\t\targ[%d] - reg[%d] - '%s'\n", argiVar, argRegisterVar, argNameVar);
            }

            int functionLengthVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            Log("\t\tfunction length = %d\n", functionLengthVar);
        }
        else if (fmtVar == ARG_FUNCTION)
        {

            int iVar = 0;
            const char* functionNameVar = (const char*) &instructionDataArg[3 + iVar];
            iVar += (int)strlen(functionNameVar) + 1;

            int argCountVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            Log("\n\t\tname = '%s', ArgCount = %d\n",
            functionNameVar, argCountVar);

            for (int argiVar = 0; argiVar < argCountVar; argiVar++)
            {
                const char* argNameVar = (const char*) &instructionDataArg[3 + iVar];
                iVar += (int)strlen(argNameVar) + 1;

                Log("\t\targ[%d] - '%s'\n", argiVar, argNameVar);
            }

            int functionLengthVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            Log("\t\tfunction length = %d\n", functionLengthVar);
        }

    }
    else
    {
        Log("\n");
    }
}

#endif

// Out-of-line copies of inline members, kept alive by taking their addresses:
static GASValue& (GASEnvironment::*const EmitTop1)() = &GASEnvironment::Top1;
static bool (GASValue::*const EmitIsPrimitive)() const = &GASValue::IsPrimitive;
// FUNCTION: 0x00931870 GASEnvironment::Top1
// FUNCTION: 0x00982910 GASValue::IsPrimitive

// FUNCTION: 0x0091F910 GASString::~GASString
// FUNCTION: 0x00937190 std::ghash_set<RecursionDescr>::add<node_ref>
// FUNCTION: 0x00972830 std::ghash_set<GASFunctionObject>::find_index_core

// FUNCTION: 0x00910170 GFxLoadProcess::GetStream
// FUNCTION: 0x00928250 std::ghash_set<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_hashf,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_althashf,std::ghashset_entry<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >,std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_hashf> >::add<std::ghash_node<enum GASBuiltinType,GPtr<GASObject>,std::gfixed_size_hash<enum GASBuiltinType> >::node_ref>
// FUNCTION: 0x0092FD00 GFxActionLogger::IsVerboseActionErrors
