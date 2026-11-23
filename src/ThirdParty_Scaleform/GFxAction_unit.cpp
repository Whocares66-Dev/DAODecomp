// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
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

void GASKeyAsObject::KeyAddListener(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyAddListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject* listenerObjVar = fnArg.Arg(0).IsObject() ? fnArg.Arg(0).ToObject() : 0;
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

void GASKeyAsObject::KeyRemoveListener(const GASFnCall& fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyRemoveListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject* listenerObjVar = fnArg.Arg(0).IsObject() ? fnArg.Arg(0).ToObject() : 0;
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

static void GAS_ASnativeMouseButtonStates(const GASFnCall& fnArg)
{
    if (fnArg.NArgs >= 1)
    {
        UInt maskVar = fnArg.Arg(0).ToUInt32(fnArg.Env);
        fnArg.Result->SetBool((fnArg.Env->GetMovieRoot()->MouseButtons & maskVar) == maskVar);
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
            GPtr<GASFunctionObject> funcVar = *new GASFunctionObject(GAS_ASnativeMouseButtonStates);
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
    GASFunctionRef movieClipCtorVar (*new GASFunctionObject(GASMovieClipProto::GlobalCtor));
    GASFunctionRef functionCtorVar (*new GASFunctionCtorFunction(&scVar));
    GASFunctionRef soundCtorVar (*new GASFunctionObject (GASSoundProto::GlobalCtor));
    GASFunctionRef buttonCtorVar (*new GASFunctionObject (GASButtonProto::GlobalCtor));
    GASFunctionRef textFieldCtorVar (*new GASFunctionObject (GASTextFieldProto::GlobalCtor));
    GASFunctionRef colorCtorVar (*new GASFunctionObject (GASColorProto::GlobalCtor));
#ifndef GFC_NO_FXPLAYER_AS_TRANSFORM
    GASFunctionRef transformCtorVar (*new GASFunctionObject (GASTransformProto::GlobalCtor));
#endif
#ifndef GFC_NO_FXPLAYER_AS_MATRIX
    GASFunctionRef matrixCtorVar (*new GASFunctionObject (GASMatrixProto::GlobalCtor));
#endif
#ifndef GFC_NO_FXPLAYER_AS_POINT
    GASFunctionRef ointCtorVar (*new GASPointCtorFunction(&scVar));
#endif
#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE
    GASFunctionRef rectangleCtorVar (*new GASFunctionObject (GASRectangleProto::GlobalCtor));
#endif
#ifndef GFC_NO_FXPLAYER_AS_COLORTRANSFORM
    GASFunctionRef colorTransformCtorVar (*new GASFunctionObject (GASColorTransformProto::GlobalCtor));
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
    GASFunctionRef loadVarsCtorVar (*new GASFunctionObject (GASLoadVarsProto::GlobalCtor));
    GASFunctionRef textFormatCtorVar (*new GASTextFormatCtorFunction(&scVar));

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
    GASFunctionRef xmlCtor (*new GASFunctionObject(GASXmlProto::GlobalCtor));
    GASFunctionRef xmlNodeCtor (*new GASFunctionObject(GASXmlNodeProto::GlobalCtor));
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

void GASActionBuffer::ProcessDeclDict(GASStringContext *scArg, UInt startPcArg, UInt stopPcArg, class GFxActionLogger &logArg)
{
    GASSERT(stopPcArg <= GetLength());
    const UByte* bufferVar = GetBufferPtr();

    if (DeclDictProcessedAt == (int)startPcArg)
    {

        UInt countVar = bufferVar[startPcArg + 3] | (bufferVar[startPcArg + 4] << 8);
        GASSERT(Dictionary.size() == countVar);
        GUNUSED(countVar);
        return;
    }

    if (DeclDictProcessedAt != -1)
    {
        if (logArg.IsVerboseActionErrors())
        logArg.LogScriptError("Error: ProcessDeclDict(%d, %d) - DeclDict was already processed at %d\n",
        startPcArg,
        stopPcArg,
        DeclDictProcessedAt);
        return;
    }

    DeclDictProcessedAt = (int)startPcArg;

    UInt iVar = startPcArg;
    UInt lengthVar = bufferVar[iVar + 1] | (bufferVar[iVar + 2] << 8);
    UInt countVar = bufferVar[iVar + 3] | (bufferVar[iVar + 4] << 8);
    iVar += 2;
    GUNUSED(lengthVar);
    GASSERT(startPcArg + 3 + lengthVar == stopPcArg);

    Dictionary.resize(countVar);

    for (UInt ctVar = 0; ctVar < countVar; ctVar++)
    {

        Dictionary[ctVar] = scArg->CreateString((const char*) &bufferVar[3 + iVar]);

        while (bufferVar[3 + iVar])
        {

            if (iVar >= stopPcArg)
            {
                if (logArg.IsVerboseActionErrors())
                logArg.LogScriptError("Error: Action buffer dict length exceeded\n");

                while (ctVar < countVar)
                {
                    Dictionary[ctVar] = scArg->CreateString("<invalid>");
                    ctVar++;
                }
                return;
            }
            iVar++;
        }
        iVar++;
    }
}

void GASActionBuffer::Execute(GASEnvironment* envArg)
{

    GTL::garray<GASWithStackEntry> emptyWithStackVar;
    Execute(envArg, 0, GetLength(), NULL, emptyWithStackVar, Exec_Unknown );

}

#ifdef GFXACTION_COUNT_OPS

UInt Execute_OpCounters[256] =
{
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,

    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

UInt Execute_PushDataTypeCounter[16] =
{
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

UInt Execute_NotType[16] =
{
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};
#endif

void GASActionBuffer::Execute(
GASEnvironment* envArg,
int startPcArg,
int execBytesArg,
GASValue* retvalArg,
const GTL::garray<GASWithStackEntry>& initialWithStackArg,
ExecuteType execTypeArg)
{
    GASSERT(envArg);

    GTL::garray<GASWithStackEntry> withStackVar(initialWithStackArg);

    UInt versionVar = envArg->GetTarget()->GetVersion();
    bool isFunction2Var = (execTypeArg == Exec_Function2);
    const UByte* bufferVar = GetBufferPtr();

#if 0

    if (PeriodicEvents.Expired()) {
        PeriodicEvents.PollEventHandlers(envArg);
    }
#endif

    GFxASCharacter* const originalTargetVar = envArg->GetTarget();
    bool isOriginalTargetValidVar = envArg->IsTargetValid();
    GFxActionLogger logVar(originalTargetVar, pBufferData->GetFileName());
    const bool verboseActionVar = logVar.IsVerboseAction();
    const bool verboseActionErrorsVar = logVar.IsVerboseActionErrors();

    class ASLoggerHelper
    {
        GASEnvironment* Env;
        GFxActionLogger* pPrevLog;

        public:
        ASLoggerHelper(GASEnvironment* envArg, GFxActionLogger* logArg): Env(envArg)
        {
            pPrevLog = Env->GetASLogger();
            Env->SetASLogger(logArg);
        };
        ~ASLoggerHelper()
        {
            Env->SetASLogger(pPrevLog);
        };
    };

    ASLoggerHelper asLoggerHelperVar(envArg, &logVar);

    if (verboseActionVar) logVar.LogAction("\n");

    int stopPcVar = startPcArg + execBytesArg;

    for (int pcVar = startPcArg; pcVar < stopPcVar; )
    {

        while (withStackVar.size() > 0
        && pcVar >= withStackVar.back().BlockEndPc)
        {

            withStackVar.resize(withStackVar.size() - 1);
        }

        int actionIdVar = bufferVar[pcVar];

#ifdef GFXACTION_COUNT_OPS
        Execute_OpCounters[actionIdVar]++;
#endif

        if ((actionIdVar & 0x80) == 0)
        {
            if (verboseActionVar)
            {
                logVar.LogAction("EX: %4.4X\t", pcVar);
                logVar.LogDisasm(&bufferVar[pcVar]);
            }

            switch (actionIdVar)
            {
                default:
                break;

                case 0x00:
                return;

                case 0x04:
                if (envArg->IsTargetValid())
                envArg->GetTarget()->GotoFrame(envArg->GetTarget()->GetCurrentFrame() + 1);
                break;

                case 0x05:
                if (envArg->IsTargetValid())
                envArg->GetTarget()->GotoFrame(envArg->GetTarget()->GetCurrentFrame() - 1);
                break;

                case 0x06:
                if (envArg->IsTargetValid())
                envArg->GetTarget()->SetPlayState(GFxMovie::Playing);
                break;

                case 0x07:
                if (envArg->IsTargetValid())
                envArg->GetTarget()->SetPlayState(GFxMovie::Stopped);
                break;

                case 0x08:
                case 0x09:
                break;

                case 0x0A:
                {
                    envArg->Top1().Add(envArg, envArg->Top());
                    envArg->Drop1();
                    break;
                }
                case 0x0B:
                {
                    envArg->Top1().Sub(envArg, envArg->Top());
                    envArg->Drop1();
                    break;
                }
                case 0x0C:
                {
                    envArg->Top1().Mul(envArg, envArg->Top());
                    envArg->Drop1();
                    break;
                }
                case 0x0D:
                {
                    envArg->Top1().Div(envArg, envArg->Top());
                    envArg->Drop1();
                    break;
                }
                case 0x0E:
                {
                    envArg->Top1().SetBool(envArg->Top1().IsEqual (envArg, envArg->Top()));
                    envArg->Drop1();
                    break;
                }
                case 0x0F:
                {
                    envArg->Top1() = envArg->Top1().Compare (envArg, envArg->Top(), -1);
                    envArg->Drop1();
                    break;
                }
                case 0x10:
                {
                    envArg->Top1().SetBool(envArg->Top1().ToBool(envArg) && envArg->Top().ToBool(envArg));
                    envArg->Drop1();
                    break;
                }
                case 0x11:
                {
                    envArg->Top1().SetBool(envArg->Top1().ToBool(envArg) || envArg->Top().ToBool(envArg));
                    envArg->Drop1();
                    break;
                }
                case 0x12:
                {
                    GASValue& topValVar = envArg->Top();

                    if (topValVar.GetType() == GASValue::BOOLEAN)
                    {

                        topValVar.V.BooleanValue = !topValVar.V.BooleanValue;
                    }
                    else if (topValVar.GetType() == GASValue::UNDEFINED)
                    {
                        topValVar.T.Type = GASValue::BOOLEAN;
                        topValVar.V.BooleanValue = true;
                    }
                    else
                    {
                        topValVar.SetBool(!topValVar.ToBool(envArg));
                    }
                    break;
                }
                case 0x13:
                {
                    envArg->Top1().SetBool(envArg->Top1().ToStringVersioned(envArg, versionVar) == envArg->Top().ToStringVersioned(envArg, versionVar));
                    envArg->Drop1();
                    break;
                }
                case 0x14:
                {
                    envArg->Top().SetInt(envArg->Top().ToStringVersioned(envArg, versionVar).GetLength());
                    break;
                }
                case 0x15:
                {
                    GASString retValVar(GASStringProto::StringSubstring(
                    envArg->Top(2).ToStringVersioned(envArg, versionVar),
                    envArg->Top1().ToInt32(envArg) - 1,
                    envArg->Top().ToInt32(envArg) ));
                    envArg->Drop2();
                    envArg->Top().SetString(retValVar);
                    break;
                }
                case 0x17:
                {

                    envArg->Drop1();
                    break;
                }
                case 0x18:
                {
                    envArg->Top().SetInt(envArg->Top().ToInt32(envArg));
                    break;
                }
                case 0x1C:
                {

                    GASValue& variableVar = envArg->Top();
                    GASString varStringVar(variableVar.ToString(envArg));

                    if (envArg->IsCaseSensitive())
                    {
                        if (varStringVar == envArg->GetBuiltin(GASBuiltin_NaN))
                        variableVar.SetNumber(GASNumberUtil::NaN());
                        else if (varStringVar == envArg->GetBuiltin(GASBuiltin_Infinity))
                        variableVar.SetNumber(GASNumberUtil::POSITIVE_INFINITY());
                        else if (varStringVar == envArg->GetBuiltin(GASBuiltin_minusInfinity_))
                        variableVar.SetNumber(GASNumberUtil::NEGATIVE_INFINITY());
                        else
                        if (!envArg->GetVariable(varStringVar, &variableVar, &withStackVar))
                        variableVar.SetUndefined();
                    }
                    else
                    {
                        if (envArg->GetBuiltin(GASBuiltin_NaN).CompareBuiltIn_CaseInsensitive(varStringVar))
                        variableVar.SetNumber(GASNumberUtil::NaN());
                        else if (envArg->GetBuiltin(GASBuiltin_Infinity).CompareBuiltIn_CaseInsensitive(varStringVar))
                        variableVar.SetNumber(GASNumberUtil::POSITIVE_INFINITY());
                        else if (envArg->GetBuiltin(GASBuiltin_minusInfinity_).CompareBuiltIn_CaseInsensitive(varStringVar))
                        variableVar.SetNumber(GASNumberUtil::NEGATIVE_INFINITY());
                        else
                        if (!envArg->GetVariable(varStringVar, &variableVar, &withStackVar))
                        variableVar.SetUndefined();
                    }

                    if (verboseActionVar)
                    {
                        GASString svVar(variableVar.ToDebugString(envArg));
                        if (!variableVar.ToObjectInterface(envArg))
                        {
                            logVar.LogAction("-- get var: %s=%s\n",
                            varStringVar.ToCStr(), svVar.ToCStr());
                        }
                        else
                        {
                            logVar.LogAction("-- get var: %s=%s at %p\n",
                            varStringVar.ToCStr(), svVar.ToCStr(),
                            variableVar.ToObjectInterface(envArg));
                        }
                    }

                    break;
                }
                case 0x1D:
                {
                    envArg->SetVariable(envArg->Top1().ToString(envArg), envArg->Top(), &withStackVar);

                    if (verboseActionVar)
                    {
                        GASString s1Var(envArg->Top1().ToDebugString(envArg));
                        logVar.LogAction("-- set var: %s \n", s1Var.ToCStr());
                    }

                    envArg->Drop2();
                    break;
                }
                case 0x20:
                {
                    GFxASCharacter* targetVar = 0;

                    GASValue targetValVar = envArg->Top();
                    if (!targetValVar.IsString() && !targetValVar.IsCharacter())
                    {
                        targetValVar.SetString(targetValVar.ToStringVersioned(envArg, versionVar));
                    }

                    if (targetValVar.IsString())
                    {
                        if (targetValVar.ToString(envArg).IsEmpty())
                        {

                            targetVar = originalTargetVar;
                        }
                        else
                        {

                            GASValue valVar;
                            envArg->GetVariable(envArg->Top().ToString(envArg), &valVar, &withStackVar, &targetVar);

                            if (verboseActionVar)
                            {
                                GASString s1Var(envArg->Top().ToDebugString(envArg));

                                if (targetVar && targetVar->IsASCharacter())
                                logVar.LogAction("-- ActionSetTarget2: %s (%d)\n",
                                s1Var.ToCStr(),
                                targetVar->ToASCharacter()->GetId().GetIdIndex());
                                else
                                logVar.LogAction("-- ActionSetTarget2: %s - no target found\n",
                                s1Var.ToCStr());
                            }
                        }
                    }
                    else if (targetValVar.IsCharacter())
                    {
                        targetVar = envArg->Top().ToASCharacter(envArg);
                    }
                    else
                    {
                        GASSERT(0);
                    }

                    if (!targetVar)
                    {
                        if (verboseActionErrorsVar)
                        {
                            GASString svVar(targetValVar.ToDebugString(envArg));
                            logVar.LogScriptError("Error: SetTarget2(tellTarget) with invalid target '%s'.\n",
                            svVar.ToCStr());
                        }

                        envArg->SetInvalidTarget(originalTargetVar);
                    }
                    else
                    {
                        envArg->SetTarget(targetVar);
                    }
                    envArg->Drop (1);
                    break;
                }
                case 0x21:
                {
                    envArg->Top1().ConvertToStringVersioned(envArg, versionVar);
                    envArg->Top1().StringConcat(envArg, envArg->Top().ToStringVersioned(envArg, versionVar));
                    envArg->Drop1();
                    break;
                }
                case 0x22:
                {

                    GFxASCharacter* targetPtrVar = envArg->FindTargetByValue(envArg->Top1());
                    if (targetPtrVar)
                    {

                        GFxASCharacter::StandardMember memberVar =
                        (GFxASCharacter::StandardMember) envArg->Top().ToInt32(envArg);
                        targetPtrVar->GetStandardMember(memberVar, &envArg->Top1(), 1);
                    }
                    else
                    {
                        envArg->Top1() = GASValue();
                    }
                    envArg->Drop1();
                    break;
                }

                case 0x23:
                {
                    GFxASCharacter* targetPtrVar = envArg->FindTargetByValue(envArg->Top(2));
                    if (targetPtrVar)
                    {

                        GFxASCharacter::StandardMember memberVar =
                        (GFxASCharacter::StandardMember) envArg->Top1().ToInt32(envArg);
                        targetPtrVar->SetStandardMember(memberVar, envArg->Top(), 1);
                    }
                    envArg->Drop3();
                    break;
                }

                case 0x24:
                {

                    GFxASCharacter* targetPtrVar = envArg->FindTargetByValue(envArg->Top(2));
                    if (targetPtrVar)
                    {
                        targetPtrVar->CloneDisplayObject(
                        envArg->Top1().ToString(envArg),
                        envArg->Top().ToInt32(envArg) + 16384, 0);
                    }
                    envArg->Drop3();
                    break;
                }

                case 0x25:
                {
                    GFxASCharacter* targetPtrVar = envArg->FindTargetByValue(envArg->Top());
                    if (targetPtrVar)
                    {
                        if (targetPtrVar->GetDepth() < 16384)
                        {
                            logVar.LogScriptWarning("removeMovieClip(\"%s\") failed - depth must be >= 0\n",
                            targetPtrVar->GetName().ToCStr());
                            return;
                        }
                        targetPtrVar->RemoveDisplayObject();
                    }
                    envArg->Drop1();
                    break;
                }

                case 0x26:
                {

                    GAS_GlobalTrace(GASFnCall(&envArg->Top(), NULL, envArg, 1, envArg->GetTopIndex()));
                    envArg->Drop1();
                    break;
                }

                case 0x27:
                {
                    GFxMovieRoot::DragState stVar;
                    bool lockCenterVar = envArg->Top1().ToBool(envArg);

                    stVar.pCharacter = envArg->FindTargetByValue(envArg->Top());
                    if (stVar.pCharacter == NULL)
                    {
                        if (verboseActionErrorsVar)
                        {
                            GASString s0Var(envArg->Top().ToDebugString(envArg));
                            logVar.LogScriptError("Error: StartDrag of invalid target '%s'.\n",
                            s0Var.ToCStr());
                        }
                    }

                    stVar.Bound = envArg->Top(2).ToBool(envArg);
                    if (stVar.Bound)
                    {
                        stVar.BoundLT.x = GFC_PIXELS_TO_TWIPS((Float) envArg->Top(6).ToNumber(envArg));
                        stVar.BoundLT.y = GFC_PIXELS_TO_TWIPS((Float) envArg->Top(5).ToNumber(envArg));
                        stVar.BoundRB.x = GFC_PIXELS_TO_TWIPS((Float) envArg->Top(4).ToNumber(envArg));
                        stVar.BoundRB.y = GFC_PIXELS_TO_TWIPS((Float) envArg->Top(3).ToNumber(envArg));
                        envArg->Drop(4);
                    }

                    stVar.InitCenterDelta(lockCenterVar);

                    envArg->Drop3();

                    GFxMovieRoot* movieRootVar = envArg->GetTarget()->GetMovieRoot();
                    GASSERT(movieRootVar);

                    if (movieRootVar && stVar.pCharacter)
                    movieRootVar->SetDragState(stVar);

                    break;
                }

                case 0x28:
                {
                    GFxMovieRoot* movieRootVar = envArg->GetTarget()->GetMovieRoot();
                    GASSERT(movieRootVar);

                    movieRootVar->StopDrag();
                    break;
                }

                case 0x29:
                {
                    envArg->Top1().SetBool(envArg->Top1().ToStringVersioned(envArg, versionVar) < envArg->Top().ToStringVersioned(envArg, versionVar));

                    envArg->Drop (1);
                    break;
                }

                case 0x2A:
                {
                    if (verboseActionErrorsVar) logVar.LogScriptError("Error: Unsupported opcode %02X\n", actionIdVar);
                    break;
                }

                case 0x2B:
                {

                    const GASValue& objValVar = envArg->Top();
                    const GASValue& ctorFuncValVar = envArg->Top1();
                    GASValue rvVar(GASValue::NULLTYPE);

                    if (ctorFuncValVar.IsFunction())
                    {
                        GASFunctionRef ctorFuncVar = ctorFuncValVar.ToFunction();
                        if (!ctorFuncVar.IsNull())
                        {
                            GASObjectInterface* objVar = objValVar.ToObjectInterface(envArg);
                            if (objVar != 0)
                            {
                                GASValue rototypeValVar;
                                if (ctorFuncVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_prototype), &rototypeValVar))
                                {
                                    GASObject* rototypeVar = rototypeValVar.ToObject();
                                    if (objVar->InstanceOf(envArg, rototypeVar))
                                    {
                                        rvVar.SetAsObjectInterface(objVar);
                                    }
                                }
                                else
                                {
                                    if (verboseActionErrorsVar)
                                    logVar.LogScriptError("Error: The constructor function in 'cast' should have 'prototype'.\n");
                                }
                            }
                        }
                    }
                    else
                    {
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: The parameter of 'cast' should be a function.\n");
                    }

                    envArg->Drop2();
                    envArg->Push(rvVar);
                    break;
                }

                case 0x2C:
                {

                    GASValue ctorFuncValVar(envArg->Top());
                    int intfNumVar = envArg->Top1().ToInt32(envArg);
                    envArg->Drop2();

                    if (ctorFuncValVar.IsFunction())
                    {
                        GASFunctionRef ctorFuncVar = ctorFuncValVar.ToFunction();
                        if (!ctorFuncVar.IsNull())
                        {
                            GASValue rotoValVar;
                            if (ctorFuncVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_prototype), &rotoValVar))
                            {
                                GASObject* rotoVar = rotoValVar.ToObject();
                                if (rotoVar != 0)
                                {
                                    rotoVar->AddInterface(envArg->GetSC(), intfNumVar, NULL);
                                    for (int iVar = 0; iVar < intfNumVar; ++iVar)
                                    {
                                        const GASValue& intfValVar = envArg->Top(iVar);
                                        if (intfValVar.IsFunction())
                                        {
                                            GASFunctionRef intfFuncVar = intfValVar.ToFunction();
                                            if (!intfFuncVar.IsNull())
                                            {
                                                rotoVar->AddInterface(envArg->GetSC(), iVar, intfFuncVar.GetObjectPtr());
                                            }
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: The constructor function in 'implements' should have 'prototype'.\n");
                            }
                        }
                    }
                    else
                    {
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: The parameter of 'implements' should be a function.\n");
                    }
                    envArg->Drop(intfNumVar);
                    break;
                }

                case 0x30:
                {
                    int maxVar = envArg->Top().ToInt32(envArg);
                    if (maxVar < 1)
                    maxVar = 1;
                    envArg->Top().SetInt(GFxRandom::NextRandom() % maxVar);
                    break;
                }
                case 0x31:
                {

                    int lengthVar = envArg->Top().ToStringVersioned(envArg, versionVar).GetLength();
                    envArg->Top().SetInt(lengthVar);
                    break;
                }
                case 0x32:
                {

                    envArg->Top().SetInt(envArg->Top().ToString(envArg)[0]);
                    break;
                }
                case 0x33:
                {
                    char bufVar[2];
                    bufVar[0] = char(envArg->Top().ToInt32(envArg));
                    bufVar[1] = 0;
                    envArg->Top().SetString(envArg->CreateString(bufVar));
                    break;
                }

                case 0x34:

                envArg->Push((GASNumber)floorf(envArg->GetTarget()->GetMovieRoot()->GetTimer() * 1000.0f));
                break;

                case 0x35:
                {
                    GASString retValVar(GASStringProto::StringSubstring(
                    envArg->Top(2).ToStringVersioned(envArg, versionVar),
                    envArg->Top1().ToInt32(envArg) - 1,
                    envArg->Top().ToInt32(envArg) ));
                    envArg->Drop2();
                    envArg->Top().SetString(retValVar);
                    break;
                }

                case 0x36:
                {

                    GASString sVar(envArg->Top().ToStringVersioned(envArg, versionVar));

                    envArg->Top().SetInt( (sVar.GetSize() == 0) ? 0 : sVar.GetCharAt(0) );
                    break;
                }

                case 0x37:
                {

                    wchar_t buffVar[2];
                    buffVar[0] = (wchar_t)envArg->Top().ToUInt32(envArg);
                    buffVar[1] = 0;
                    envArg->Top().SetString(envArg->CreateString(buffVar));
                    break;
                }
                case 0x3A:
                {

                    bool retValVar = false;
                    const GASValue& top1Var = envArg->Top1();
                    if (versionVar <= 6 && (top1Var.IsNull() || top1Var.IsUndefined()))
                    {
                        const GASString& memberNameVar = envArg->Top().ToString(envArg);
                        GASValue ownerValVar;
                        if (envArg->FindOwnerOfMember(memberNameVar, &ownerValVar, &withStackVar))
                        {
                            GASObjectInterface *iobjVar = ownerValVar.ToObjectInterface(envArg);
                            if (iobjVar)
                            {
                                retValVar = iobjVar->DeleteMember(envArg->GetSC(), memberNameVar);
                            }
                        }
                    }
                    else
                    {
                        GASObjectInterface *iobjVar = envArg->Top1().ToObjectInterface(envArg);
                        if (iobjVar)
                        retValVar = iobjVar->DeleteMember(envArg->GetSC(), envArg->Top().ToString(envArg));
                    }

                    envArg->Drop1();
                    envArg->Top().SetBool(retValVar);
                    break;
                }
                case 0x3B:
                {
                    GASString memberNameVar(envArg->Top().ToString(envArg));
                    GASValue ownerValVar;
                    GASObjectInterface *iobjVar = NULL;

                    bool foundVar = false;
                    if (memberNameVar.IsNotPath() || !envArg->IsPath(memberNameVar))
                    {
                        foundVar = envArg->FindOwnerOfMember(memberNameVar, &ownerValVar, &withStackVar);
                    }
                    else
                    {

                        bool retValVar = envArg->FindVariable(memberNameVar, NULL, &withStackVar, NULL, &ownerValVar, false, &memberNameVar);
                        foundVar = (retValVar && !ownerValVar.IsUndefined());
                    }

                    if (foundVar)
                    {
                        iobjVar = ownerValVar.ToObjectInterface(envArg);
                        if (iobjVar)
                        {
                            envArg->Top().SetBool(iobjVar->DeleteMember(envArg->GetSC(), memberNameVar));
                        }
                    }
                    if (!iobjVar)
                    {
                        envArg->Top().SetBool(false);
                    }
                    break;
                }

                case 0x3C:
                {
                    GASString varnameVar(envArg->Top1().ToString(envArg));

                    if (isFunction2Var || (execTypeArg == GASActionBuffer::Exec_Function))
                    envArg->SetLocal(varnameVar, envArg->Top());
                    else
                    envArg->SetVariable(varnameVar, envArg->Top(), &withStackVar);

                    envArg->Drop2();
                    break;
                }

                case 0x3D:
                {
                    GASValue functionVar;
                    GASValue ownerVar;
                    bool invokeFunctionVar=true;

                    if (envArg->Top().GetType() == GASValue::STRING)
                    {

                        const GASString functionNameVar(envArg->Top().ToString(envArg));
                        envArg->GetVariable(functionNameVar, &functionVar, &withStackVar, 0, &ownerVar);

                        if (!functionVar.IsFunction())
                        {
                            GPtr<GASObject> objVar;
                            if (functionVar.IsObject() && (objVar = functionVar.ToObject()) && objVar->IsSuper())
                            {

                                functionVar = objVar->Get__constructor__(envArg->GetSC());

                                ownerVar.SetAsObject(objVar);
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: CallFunction - '%s' is not a function\n",
                                functionNameVar.ToCStr());
                                invokeFunctionVar=false;
                            }
                        }
                    }
                    else
                    {

                        functionVar = envArg->Top();
                    }

                    int nargsVar = (int) envArg->Top1().ToNumber(envArg);
                    GASValue resultVar;
                    if(invokeFunctionVar)
                    {

                        GASObjectInterface *ownerObjVar = ownerVar.ToObjectInterface(envArg);
                        GAS_Invoke(functionVar, &resultVar, ownerObjVar, envArg, nargsVar, envArg->GetTopIndex() - 2);
                    }
                    envArg->Drop(nargsVar + 1);
                    envArg->Top() = resultVar;

                    break;
                }
                case 0x3E:
                {

                    if (retvalArg)
                    {
                        *retvalArg = envArg->Top();
                    }
                    envArg->Drop1();

                    pcVar = stopPcVar;

                    break;
                }
                case 0x3F:
                {
                    GASNumber resultVar = 0;
                    GASNumber yVar = envArg->Top().ToNumber(envArg);
                    GASNumber xVar = envArg->Top1().ToNumber(envArg);
                    if (yVar != 0)
                    {

                        resultVar = (GASNumber) fmod(xVar, yVar);
                    }

                    envArg->Drop2();
                    envArg->Push(resultVar);
                    break;
                }
                case 0x40:
                {
                    GASString classnameVar(envArg->Top().ToString(envArg));
                    int nargsVar = (int) envArg->Top1().ToNumber(envArg);
                    envArg->Drop2();

                    if (verboseActionVar)
                    logVar.LogAction("---new object: %s\n", classnameVar.ToCStr());

                    GPtr<GASObject> newObjVar;
                    GASValue constructorVar;

                    if (envArg->GetVariable(classnameVar, &constructorVar, &withStackVar) && constructorVar.IsFunction())
                    {
                        GASFunctionRef funcVar = constructorVar.ToFunction ();
                        GASSERT (!funcVar.IsNull ());

                        newObjVar = envArg->OperatorNew(funcVar, nargsVar);

                        if (!newObjVar)
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: can't create object with unknown class '%s'\n",
                            classnameVar.ToCStr());
                        }
                    }
                    else
                    {
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: can't create object with unknown class '%s'\n",
                        classnameVar.ToCStr());
                    }

                    envArg->Drop(nargsVar);
                    envArg->Push(newObjVar);
#if 1
                    if (verboseActionVar)
                    logVar.LogAction("New object %s at %p\n", classnameVar.ToCStr(), newObjVar.GetPtr());
#endif
                    break;
                }
                case 0x41:
                {
                    const GASString varnameVar(envArg->Top().ToString(envArg));

                    if (isFunction2Var || (execTypeArg == GASActionBuffer::Exec_Function))
                    envArg->DeclareLocal(varnameVar);
                    envArg->Drop1();
                    break;
                }
                case 0x42:
                {
                    int arraySizeVar = (int) envArg->Top().ToNumber(envArg);
                    envArg->Drop1();

                    GASValue resultVar;
                    GASArrayProto::DeclareArray(GASFnCall(&resultVar, NULL, envArg, arraySizeVar, envArg->GetTopIndex()));

                    if (arraySizeVar > 0)
                    {
                        envArg->Drop(arraySizeVar);
                    }

                    envArg->Push(resultVar);
                    break;
                }

                case 0x43:
                {

                    int argCountVar = (int) envArg->Top().ToNumber(envArg);
                    GPtr<GASObject> objPtrVar = envArg->OperatorNew(envArg->GetBuiltin(GASBuiltin_Object));
                    envArg->Drop1();

                    for(int iVar=0; iVar< argCountVar; iVar++)
                    {

                        if (envArg->GetTopIndex() >=1)
                        {

                            if (envArg->Top1().GetType() == GASValue::STRING)
                            objPtrVar->SetMember(envArg, envArg->Top1().ToString(envArg), envArg->Top());
                            envArg->Drop2();
                        }
                    }

                    envArg->Push(objPtrVar.GetPtr());
                    break;
                }

                case 0x44:
                {
                    GASBuiltinType typeStrIndexVar = GASBuiltin_undefined;
                    const GASValue& topVar = envArg->Top();
                    switch(topVar.GetType())
                    {
                        case GASValue::UNDEFINED:

                        break;
                        case GASValue::STRING:
                        typeStrIndexVar = GASBuiltin_string;
                        break;
                        case GASValue::BOOLEAN:
                        typeStrIndexVar = GASBuiltin_boolean;
                        break;
                        case GASValue::CHARACTER:
                        {
                            GFxASCharacter* charVar = envArg->Top().ToASCharacter(envArg);

                            if (!charVar || (charVar && charVar->IsSprite()))
                            typeStrIndexVar = GASBuiltin_movieclip;
                            else
                            typeStrIndexVar = GASBuiltin_object;
                        }
                        break;

                        case GASValue::OBJECT:
                        typeStrIndexVar = GASBuiltin_object;
                        break;
                        case GASValue::NULLTYPE:
                        typeStrIndexVar = GASBuiltin_null;
                        break;
                        case GASValue::FUNCTION:
                        typeStrIndexVar = GASBuiltin_function;
                        break;
                        default:
                        if (topVar.IsNumber())
                        typeStrIndexVar = GASBuiltin_number;
                        else
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: typeof unknown: %02X\n", envArg->Top().GetType());
                        }
                        break;
                    }

                    envArg->Top().SetString(envArg->GetBuiltin(typeStrIndexVar));
                    break;
                }

                case 0x45:
                {
                    GFxASCharacter* characterVar = envArg->Top().ToASCharacter(envArg);
                    if (characterVar)
                    envArg->Top().SetString(characterVar->GetCharacterHandle()->GetNamePath());
                    else
                    envArg->Top().SetUndefined();
                    break;
                }

                case 0x46:
                case 0x55:
                {
                    const GASObjectInterface* iobjVar = 0;
                    GASValue varNameVar = envArg->Top();
                    envArg->Drop1();

                    GASValue nullvalueVar;
                    nullvalueVar.SetNull();
                    envArg->Push(nullvalueVar);

                    if (actionIdVar == 0x55)
                    {

                        iobjVar = varNameVar.ToObjectInterface(envArg);
                        if (!iobjVar)
                        break;
                    }
                    else
                    {
                        GASString varStringVar(varNameVar.ToString(envArg));
                        GASValue variableVar;
                        if (envArg->GetVariable(varStringVar, &variableVar, &withStackVar))
                        {
                            iobjVar = variableVar.ToObjectInterface(envArg);
                            if (!iobjVar)
                            break;
                        }
                        else
                        break;
                    }

                    if (verboseActionVar)
                    logVar.LogAction("---enumerate - Push: NULL\n");

                    struct EnumerateOpVisitor : public GASObjectInterface::MemberVisitor
                    {
                        GASEnvironment* pEnv;
                        GFxActionLogger* pLog;

                        EnumerateOpVisitor(GASEnvironment* envArg, GFxActionLogger* logArg)
                        { pEnv = envArg; pLog = logArg; }
                        virtual void Visit(const GASString& nameArg, const GASValue& valArg, UByte flagsArg)
                        {
                            GUNUSED2(valArg, flagsArg);
                            pEnv->Push(nameArg);
                            pLog->LogAction("---enumerate - Push: %s\n", nameArg.ToCStr());
                        }
                    };

                    EnumerateOpVisitor memberVisitorVar(envArg, &logVar);
                    iobjVar->VisitMembers(envArg->GetSC(), &memberVisitorVar,
                    GASObjectInterface::VisitMember_Prototype|
                    GASObjectInterface::VisitMember_ChildClips);
                    break;
                }

                case 0x47:
                {
                    envArg->Top1().Add (envArg, envArg->Top());
                    envArg->Drop1();
                    break;
                }
                case 0x48:
                {
                    envArg->Top1() = envArg->Top1().Compare (envArg, envArg->Top(), -1);
                    envArg->Drop1();
                    break;
                }
                case 0x49:
                {

                    envArg->Top1().SetBool(envArg->Top1().IsEqual (envArg, envArg->Top()));
                    envArg->Drop1();
                    break;
                }
                case 0x4A:
                {
                    envArg->Top().ConvertToNumber(envArg);
                    break;
                }
                case 0x4B:
                {
                    envArg->Top().ConvertToStringVersioned(envArg, versionVar);
                    break;
                }
                case 0x4C:
                envArg->Push(envArg->Top());
                break;

                case 0x4D:
                {
                    GASValue tempVar = envArg->Top1();
                    envArg->Top1() = envArg->Top();
                    envArg->Top() = tempVar;
                    break;
                }
                case 0x4E:
                {

                    GASValue& top1RefVar = envArg->Top1();
                    GASObjectInterface *objPtrVar = top1RefVar.ToObjectInterface(envArg);

                    if (!objPtrVar)
                    {

                        GASValue objValVar = envArg->PrimitiveToTempObject(1);
                        if ((objPtrVar = objValVar.ToObject())!=0)
                        {
                            if (!objPtrVar->GetMember(envArg, envArg->Top().ToString(envArg), &top1RefVar))
                            {
                                top1RefVar.SetUndefined();
                            }
                        }
                        else
                        {
                            top1RefVar.SetUndefined();
                        }
                    }
                    else
                    {

                        GPtr<GASObject> objSaveVar;
                        if (top1RefVar.IsObject() || top1RefVar.IsFunction())
                        objSaveVar = top1RefVar.ToObject();

                        top1RefVar.SetUndefined();

                        GASString memberVar(envArg->Top().ToString(envArg));
                        objPtrVar->GetMember(envArg, memberVar, &top1RefVar);

                        if (verboseActionVar)
                        {
                            GASString s1Var(top1RefVar.ToDebugString(envArg));

                            if (top1RefVar.ToObjectInterface(envArg) == NULL)
                            {
                                logVar.LogAction("-- GetMember %s=%s\n",
                                memberVar.ToCStr(), s1Var.ToCStr());
                            }
                            else
                            {
                                logVar.LogAction("-- GetMember %s=%s at %p\n",
                                memberVar.ToCStr(), s1Var.ToCStr(),
                                top1RefVar.ToObjectInterface(envArg));
                            }
                        }
                    }

                    envArg->Drop1();
                    break;
                }
                case 0x4F:
                {
                    GASObjectInterface* iobjVar = envArg->Top(2).ToObjectInterface(envArg);
                    if (iobjVar)
                    {
                        GASString memberVar(envArg->Top1().ToString(envArg));
                        iobjVar->SetMember(envArg, memberVar, envArg->Top());

                        if (verboseActionVar)
                        {
                            GASString s2Var(envArg->Top(2).ToDebugString(envArg));
                            GASString s0Var(envArg->Top().ToDebugString(envArg));

                            logVar.LogAction("-- SetMember %s.%s=%s\n",
                            s2Var.ToCStr(), memberVar.ToCStr(), s0Var.ToCStr());
                        }
                    }
                    else
                    {

                        if (verboseActionVar)
                        {
                            GASString s2Var(envArg->Top(2).ToDebugString(envArg));
                            GASString s1Var(envArg->Top1().ToDebugString(envArg));
                            GASString s0Var(envArg->Top().ToDebugString(envArg));

                            logVar.LogAction(
                            "- SetMember %s.%s=%s on invalid object\n",
                            s2Var.ToCStr(), s1Var.ToCStr(), s0Var.ToCStr());
                        }
                    }
                    envArg->Drop3();
                    break;
                }
                case 0x50:
                envArg->Top().Add(envArg, 1);
                break;
                case 0x51:
                envArg->Top().Sub(envArg, 1);
                break;
                case 0x52:
                {
                    int nargsVar = (int) envArg->Top(2).ToNumber(envArg);
                    GASValue resultVar;

                    GASString methodNameVar(envArg->Top().ToString(envArg));
                    GASObjectInterface* iobjVar = 0;

                    if (envArg->Top().IsUndefined() || methodNameVar.IsEmpty())
                    {

                        GASValue functionVar = envArg->Top1();

                        GPtr<GASObject> objVar;
                        GASValue thisValVar;

                        if (functionVar.IsObject() && (objVar = functionVar.ToObject()) && objVar->IsSuper())
                        {

                            functionVar = objVar->Get__constructor__(envArg->GetSC());
                            thisValVar.SetAsObject(objVar);
                        }
                        else
                        {
                            envArg->GetVariable(envArg->GetBuiltin(GASBuiltin_this), &thisValVar, &withStackVar);
                        }

                        if (functionVar.IsFunction ())
                        {
                            GAS_Invoke(functionVar, &resultVar, thisValVar, envArg, nargsVar, envArg->GetTopIndex() - 3);
                        }
                        else
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: CallMethod \"as a function\" - pushed object is not a function object\n");
                        }
                    }

                    else if (!envArg->Top1().IsFunction() && (iobjVar = envArg->Top1().ToObjectInterface(envArg)) != 0)
                    {
                        GASValue methodVar;

                        if (iobjVar->IsSuper())
                        {

                            GPtr<GASSuperObject> superObjVar = static_cast<GASSuperObject*>(iobjVar);

                            GPtr<GASObject> newProtoVar = superObjVar->GetSuperProto()->FindOwner(envArg->GetSC(), methodNameVar);
                            if (newProtoVar)
                            {

                                superObjVar->SetAltProto(newProtoVar);
                            }
                            else
                            iobjVar = 0;
                        }

                        if (iobjVar)
                        {
                            if (iobjVar->GetMember(envArg, methodNameVar, &methodVar))
                            {
                                if (!methodVar.IsFunction())
                                {
                                    if (verboseActionErrorsVar)
                                    logVar.LogScriptError("Error: CallMethod - '%s' is not a method\n",
                                    methodNameVar.ToCStr());
                                }
                                else
                                {
                                    GAS_Invoke(
                                    methodVar,
                                    &resultVar,
                                    iobjVar,
                                    envArg,
                                    nargsVar,
                                    envArg->GetTopIndex() - 3);
                                }
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: CallMethod - can't find method %s\n",
                                methodNameVar.ToCStr());
                            }
                        }
                    }
                    else if (envArg->Top1().IsFunction())
                    {

                        const GASValue& thisValVar = envArg->Top1();
                        iobjVar = thisValVar.ToObject();
                        if (iobjVar != 0)
                        {
                            GASValue methodVar;
                            if (iobjVar->GetMember(envArg, methodNameVar, &methodVar))
                            {

                                GAS_Invoke(
                                methodVar,
                                &resultVar,
                                thisValVar,
                                envArg,

                                nargsVar,
                                envArg->GetTopIndex() - 3);
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: Static method '%s' is not found.\n",
                                methodNameVar.ToCStr());
                            }
                        }
                        else
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: Function is not an object for static method '%s'.\n",
                            methodNameVar.ToCStr());
                        }
                    }
                    else
                    {

                        GASValue objValVar = envArg->PrimitiveToTempObject(1);
                        if (objValVar.IsObject())
                        {
                            iobjVar = objValVar.ToObject();
                            GASValue methodVar;
                            if (iobjVar->GetMember(envArg, methodNameVar, &methodVar))
                            {
                                if (methodVar.GetType() != GASValue::FUNCTION)
                                {
                                    if (verboseActionErrorsVar)
                                    logVar.LogScriptError("Error: CallMethod - '%s' is not a method\n",
                                    methodNameVar.ToCStr());
                                }
                                else
                                {
                                    GAS_Invoke(
                                    methodVar,
                                    &resultVar,
                                    iobjVar,
                                    envArg,
                                    nargsVar,
                                    envArg->GetTopIndex() - 3);
                                }
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: CallMethod - can't find method %s\n",
                                methodNameVar.ToCStr());
                            }
                        }
                        else
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: CallMethod - '%s' on invalid object.\n",
                            methodNameVar.ToCStr());
                        }
                    }
                    envArg->Drop(nargsVar + 2);
                    envArg->Top() = resultVar;
                    break;
                }
                case 0x53:
                {
                    GASValue constructorNameVar(envArg->Top());
                    GASValue objectVar(envArg->Top1());
                    int nargsVar = (int) envArg->Top(2).ToNumber(envArg);
                    envArg->Drop3();

                    GASValue constructorVar;
                    GASString constructorNameStrVar(constructorNameVar.ToString(envArg));

                    if (verboseActionVar)
                    logVar.LogAction("---new method: %s\n", constructorNameStrVar.ToCStr());

                    if (constructorNameVar.IsUndefined() || (constructorNameVar.IsString() && constructorNameStrVar.IsEmpty()))
                    {

                        constructorVar = objectVar.ToFunction();
                    }
                    else
                    {

                        GASObjectInterface* iobjVar = objectVar.ToObjectInterface(envArg);
                        if (!iobjVar || !iobjVar->GetMember(envArg, constructorNameStrVar, &constructorVar))
                        {

                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: Method '%s' is not found.\n",
                            constructorNameStrVar.ToCStr());
                        }
                    }

                    GPtr<GASObject> newObjVar;
                    if (constructorVar.IsFunction())
                    {
                        GASFunctionRef funcVar = constructorVar.ToFunction ();
                        GASSERT (funcVar != NULL);

                        newObjVar = envArg->OperatorNew(funcVar, nargsVar);
                    }
                    else
                    {
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: can't create object with unknown ctor\n");
                    }

                    envArg->Drop(nargsVar);
                    envArg->Push(GASValue(newObjVar));
                    if (verboseActionVar)
                    logVar.LogAction("New object created at %p\n", newObjVar.GetPtr());
                    break;
                }
                case 0x54:
                {
                    const GASValue& ctorFuncValVar = envArg->Top();
                    const GASValue& objValVar = envArg->Top1();
                    bool rvVar = false;

                    if (ctorFuncValVar.IsFunction())
                    {
                        GASFunctionRef ctorFuncVar = ctorFuncValVar.ToFunction();
                        if (!ctorFuncVar.IsNull())
                        {
                            GASObjectInterface* objVar = objValVar.ToObjectInterface(envArg);
                            if (objVar != 0)
                            {
                                GASValue rototypeValVar;
                                if (ctorFuncVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_prototype), &rototypeValVar))
                                {
                                    GASObject* rototypeVar = rototypeValVar.ToObject();
                                    rvVar = objVar->InstanceOf(envArg, rototypeVar);
                                }
                                else
                                {
                                    if (verboseActionErrorsVar)
                                    logVar.LogScriptError("Error: The constructor function in InstanceOf should have 'prototype'.\n");
                                }
                            }
                        }
                    }
                    else
                    {
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: The parameter of InstanceOf should be a function.\n");
                    }

                    envArg->Drop2();
                    envArg->Push(rvVar);
                    break;
                }

                case 0x60:
                envArg->Top1().And (envArg, envArg->Top());
                envArg->Drop1();
                break;
                case 0x61:
                envArg->Top1().Or (envArg, envArg->Top());
                envArg->Drop1();
                break;
                case 0x62:
                envArg->Top1().Xor (envArg, envArg->Top());
                envArg->Drop1();
                break;
                case 0x63:
                envArg->Top1().Shl(envArg, envArg->Top());
                envArg->Drop1();
                break;
                case 0x64:
                envArg->Top1().Asr(envArg, envArg->Top());
                envArg->Drop1();
                break;
                case 0x65:
                envArg->Top1().Lsr(envArg, envArg->Top());
                envArg->Drop1();
                break;
                case 0x66:
                if (!envArg->Top1().TypesMatch(envArg->Top()))
                {

                    envArg->Top1().SetBool(false);
                    envArg->Drop1();
                }
                else
                {
                    envArg->Top1().SetBool(envArg->Top1().IsEqual (envArg, envArg->Top()));
                    envArg->Drop1();
                }
                break;
                case 0x67:
                envArg->Top1() = envArg->Top1().Compare (envArg, envArg->Top(), 1);
                envArg->Drop1();
                break;
                case 0x68:
                envArg->Top1().SetBool(envArg->Top1().ToStringVersioned(envArg, versionVar) > envArg->Top().ToStringVersioned(envArg, versionVar));
                envArg->Drop1();
                break;

                case 0x69:
                {

                    GASValue superClassCtorValVar = envArg->Top();
                    GASValue subClassCtorValVar = envArg->Top1();
                    GASFunctionRef superClassCtorVar = superClassCtorValVar.ToFunction();
                    GASFunctionRef subClassCtorVar = subClassCtorValVar.ToFunction();
                    if (!superClassCtorVar.IsNull() && !subClassCtorVar.IsNull())
                    {
                        GASValue superProtoValVar;
                        if (!superClassCtorVar->GetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_prototype), &superProtoValVar) ||
                        !superProtoValVar.IsObject())
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: can't extends by the class w/o prototype.\n");
                        }
                        else
                        {
                            GPtr<GASObject> superProtoVar = superProtoValVar.ToObject();

                            GPtr<GASObject> newSubclassProtoVar = *new GASObjectProto(envArg->GetSC(), superProtoVar);

                            subClassCtorVar->SetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_prototype), GASValue(newSubclassProtoVar));
                            newSubclassProtoVar->Set__constructor__(envArg->GetSC(), superClassCtorVar);
                        }
                    }
                    else
                    {
                        if (superClassCtorVar.IsNull())
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: can't extends with unknown super class.\n");
                        else
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: can't extends the unknown class.\n");
                    }

                    envArg->Drop2();
                    break;
                }
            }
            pcVar++;
        }
        else
        {
            if (verboseActionVar)
            logVar.LogAction("EX: %4.4X\t", pcVar); logVar.LogDisasm(&bufferVar[pcVar]);

            int lengthVar = bufferVar[pcVar + 1] | (bufferVar[pcVar + 2] << 8);
            int nextPcVar = pcVar + lengthVar + 3;

            switch (actionIdVar)
            {
                default:
                break;

                case 0x81:
                {

                    if (envArg->IsTargetValid())
                    {
                        int frameVar = bufferVar[pcVar + 3] | (bufferVar[pcVar + 4] << 8);
                        if (envArg->GetTarget())
                        envArg->GetTarget()->GotoFrame(frameVar);
                    }
                    break;
                }

                case 0x83:
                {

                    const char* urlVar = (const char*) &(bufferVar[pcVar + 3]);
                    UInt urlLenVar = (UInt)strlen(urlVar);
                    const char* targetPathVar = (const char*) &(bufferVar[pcVar + 3 + urlLenVar + 1]);

                    if (verboseActionVar)
                    logVar.LogAction("GetURL - path: %s  URL: %s", targetPathVar, urlVar);

                    if (strncmp(urlVar, "FSCommand:", 10) == 0)
                    {
                        GFxFSCommandHandler *handlerVar =
                        originalTargetVar->GetMovieRoot()->pFSCommandHandler;
                        if (handlerVar)
                        {

                            handlerVar->Callback(envArg->GetTarget()->GetMovieRoot(), urlVar + 10, targetPathVar);
                        }
                    }
                    else
                    {

                        envArg->GetMovieRoot()->AddLoadQueueEntry(targetPathVar, urlVar, envArg);
                    }
                    break;
                }

                case 0x87:
                {
                    int regVar = bufferVar[pcVar + 3];

                    if (isFunction2Var)
                    {
                        *(envArg->LocalRegisterPtr(regVar)) = envArg->Top();

                        if (verboseActionVar)
                        {
                            GASString s0Var(envArg->Top().ToDebugString(envArg));
                            logVar.LogAction(
                            "-------------- local register[%d] = '%s'",
                            regVar, s0Var.ToCStr());

                            GASObjectInterface* iobjVar = envArg->Top().ToObjectInterface(envArg);
                            if (iobjVar)
                            logVar.LogAction(" at %p", iobjVar);
                            logVar.LogAction("\n");
                        }
                    }
                    else if (regVar >= 0 && regVar < 4)
                    {
                        envArg->GetGlobalRegister(regVar) = envArg->Top();

                        if (verboseActionVar)
                        {
                            GASString s0Var(envArg->Top().ToDebugString(envArg));
                            logVar.LogAction(
                            "-------------- global register[%d] = '%s'",
                            regVar, s0Var.ToCStr());

                            GASObjectInterface* iobjVar = envArg->Top().ToObjectInterface(envArg);
                            if (iobjVar)
                            logVar.LogAction(" at %p", iobjVar);
                            logVar.LogAction("\n");
                        }
                    }
                    else
                    {
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError("Error: StoreRegister[%d] - register out of bounds!", regVar);
                    }

                    break;
                }

                case 0x88:
                {
                    int iVar = pcVar;

                    iVar += 2;

                    ProcessDeclDict(envArg->GetSC(), pcVar, nextPcVar, logVar);

                    break;
                }

                case 0x8A:
                {
                    GFxSprite* targetPtrVar = envArg->IsTargetValid() ? envArg->GetTarget()->ToSprite() : 0;
                    if (targetPtrVar)
                    {
                        UInt frameVar = bufferVar[pcVar + 3] | (bufferVar[pcVar + 4] << 8);
                        UInt skipCountVar = bufferVar[pcVar + 5];

                        UInt totalFramesVar = targetPtrVar->GetFrameCount();
                        if (totalFramesVar > 0 && frameVar >= totalFramesVar)
                        frameVar = totalFramesVar - 1;

                        if (frameVar >= targetPtrVar->GetLoadingFrame())
                        {

                            UInt lenVar = GetLength();
                            UInt curpcVar = (UInt)nextPcVar;
                            for(UInt iVar = 0; iVar < skipCountVar && curpcVar < lenVar; ++iVar)
                            {
                                UByte cmdVar = bufferVar[curpcVar++];
                                if (cmdVar & 0x80)
                                {

                                    curpcVar += (bufferVar[curpcVar] | (bufferVar[curpcVar + 1] << 8));
                                    curpcVar += 2;
                                }
                            }
                            UInt nextOffsetVar = curpcVar;

                            if (nextOffsetVar >= lenVar)
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError(
                                "Error: WaitForFrame branch to offset %d - this section only runs to %d\n",
                                nextPcVar, stopPcVar);
                            }
                            else
                            {
                                nextPcVar = (int)nextOffsetVar;
                            }
                        }
                    }

                    break;
                }

                case 0x8B:
                {

                    const char* targetNameVar = (const char*) &bufferVar[pcVar + 3];
                    if (targetNameVar[0] == 0)
                    {
                        envArg->SetTarget(originalTargetVar);
                    }
                    else
                    {
                        GASString targetNamePtrVar(envArg->CreateString(targetNameVar));
                        GFxASCharacter *targetPtrVar = envArg->FindTarget(targetNamePtrVar);

                        if (!targetPtrVar)
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: SetTarget(tellTarget) with invalid target '%s'.\n",
                            targetNameVar);
                            envArg->SetInvalidTarget(originalTargetVar);
                        }
                        else
                        {
                            envArg->SetTarget(targetPtrVar);
                        }
                    }
                    break;
                }

                case 0x8C:
                {

                    if (envArg->IsTargetValid())
                    {
                        char* frameLabelVar = (char*) &bufferVar[pcVar + 3];
                        GFxSprite* spriteVar = envArg->GetTarget()->ToSprite();
                        if (spriteVar)
                        spriteVar->GotoLabeledFrame(frameLabelVar);
                    }
                    break;
                }

                case 0x8D:
                {

                    envArg->Drop1();
                    break;
                }

                case 0x8E:
                {
                    GASAsFunctionDef* funcDefVar = new GASAsFunctionDef (this, envArg, nextPcVar, withStackVar);
                    funcDefVar->SetExecType(GASActionBuffer::Exec_Function2);

                    int iVar = pcVar;
                    iVar += 3;

                    GASString nameVar = envArg->CreateString((const char*) &bufferVar[iVar]);
                    iVar += (int)nameVar.GetSize() + 1;

                    int nargsVar = bufferVar[iVar] | (int(bufferVar[iVar + 1]) << 8);
                    iVar += 2;

                    UByte registerCountVar = bufferVar[iVar];
                    iVar += 1;
                    funcDefVar->SetLocalRegisterCount(registerCountVar);

                    UInt16 flagsVar = bufferVar[iVar] | (UInt16(bufferVar[iVar + 1]) << 8);
                    iVar += 2;
                    funcDefVar->SetFunction2Flags(flagsVar);

                    for (int nVar = 0; nVar < nargsVar; nVar++)
                    {
                        int argRegisterVar = bufferVar[iVar];
                        iVar++;

                        UInt lengthVar = (UInt)strlen((const char*) &bufferVar[iVar]);
                        GASSERT((lengthVar + iVar) <= GetLength());
                        GASString argstrVar(envArg->CreateString((const char*) &bufferVar[iVar], lengthVar));

                        iVar += (int)funcDefVar->AddArg(argRegisterVar, argstrVar).Name.GetSize() + 1;
                    }

                    int lengthVar = bufferVar[iVar] | (bufferVar[iVar + 1] << 8);
                    iVar += 2;
                    funcDefVar->SetLength(lengthVar);

                    nextPcVar += lengthVar;

                    GPtr<GASFunctionObject> funcObjVar = *new GASCustomFunctionObject (envArg, funcDefVar);
                    GASFunctionRef funcRefVar (funcObjVar);
                    GASLocalFrame* localFrameVar = envArg->GetTopLocalFrame ();
                    if (localFrameVar)
                    {
                        funcRefVar.SetLocalFrame (localFrameVar);
                        localFrameVar->LocallyDeclaredFuncs.set(funcObjVar.GetPtr(), 0);
                    }

                    GASValue functionValueVar(funcRefVar);
                    if (!nameVar.IsEmpty())
                    {

                        envArg->GetTarget()->SetMemberRaw(envArg->GetSC(), nameVar, functionValueVar);
                    }

                    GASStringContext* scVar = envArg->GetSC();
                    GPtr<GASFunctionProto> funcProtoVar = *new GASFunctionProto(scVar, envArg->GetPrototype(GASBuiltin_Object), funcRefVar, false);
                    funcRefVar->SetProtoAndCtor(scVar, envArg->GetPrototype(GASBuiltin_Function));

                    funcObjVar->SetMemberRaw(scVar, envArg->GetBuiltin(GASBuiltin_prototype), GASValue(funcProtoVar));

                    if (nameVar.IsEmpty())
                    {

                        envArg->Push(functionValueVar);
                    }
                    break;
                }

                case 0x8F:
                {
                    if (verboseActionErrorsVar)
                    logVar.LogScriptError("Error: Unsupported opcode %02X\n", actionIdVar);
                    break;
                }

                case 0x94:
                {

                    if (verboseActionVar)
                    logVar.LogAction("-------------- with block start: stack size is %d\n", (int)withStackVar.size());
                    if (withStackVar.size() < 8)
                    {
                        int blockLengthVar = bufferVar[pcVar + 3] | (bufferVar[pcVar + 4] << 8);
                        int blockEndVar = nextPcVar + blockLengthVar;

                        if (envArg->Top().IsCharacter())
                        {
                            GFxASCharacter* withCharVar = envArg->Top().ToASCharacter(envArg);
                            withStackVar.push_back(GASWithStackEntry(withCharVar, blockEndVar));
                        }
                        else
                        {
                            GASObject* withObjVar = envArg->Top().ToObject();
                            withStackVar.push_back(GASWithStackEntry(withObjVar, blockEndVar));
                        }
                    }
                    envArg->Drop1();
                    break;
                }

                case 0x96:
                {
                    SInt iVar = pcVar;

                    GASSERT(lengthVar > 0);

                    do
                    {
                        SPInt typeVar = bufferVar[3 + iVar];
                        iVar++;

                        if (typeVar == 4)
                        {

                            SInt regVar = bufferVar[3 + iVar];
                            iVar++;
                            if (isFunction2Var)
                            {
                                envArg->Push(*(envArg->LocalRegisterPtr(regVar)));
                                if (verboseActionVar)
                                {
                                    GASString s0Var(envArg->Top().ToDebugString(envArg));

                                    logVar.LogAction(
                                    "-------------- pushed local register[%d] = '%s'",
                                    regVar, s0Var.ToCStr());

                                    GASObjectInterface* iobjVar = envArg->Top().ToObjectInterface(envArg);
                                    if (iobjVar)
                                    logVar.LogAction(" at %p", iobjVar);
                                    logVar.LogAction("\n");
                                }
                            }
                            else if (regVar < 0 || regVar >= 4)
                            {
                                envArg->Push(GASValue());
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: push register[%d] - register out of bounds\n", regVar);
                            }
                            else
                            {
                                envArg->Push(envArg->GetGlobalRegister(regVar));
                                if (verboseActionVar)
                                {
                                    GASString s0Var(envArg->Top().ToDebugString(envArg));
                                    logVar.LogAction(
                                    "-------------- pushed global register[%d] = '%s'",
                                    regVar, s0Var.ToCStr());
                                    GASObjectInterface* iobjVar = envArg->Top().ToObjectInterface(envArg);
                                    if (iobjVar)
                                    logVar.LogAction(" at %p", iobjVar);
                                    logVar.LogAction("\n");
                                }
                            }

                        }
                        else if (typeVar == 8)
                        {
                            UInt idVar = bufferVar[3 + iVar];
                            iVar++;
                            if (idVar < Dictionary.size())
                            {

                                envArg->Push(Dictionary[idVar]);

                                if (verboseActionVar)
                                logVar.LogAction("-------------- pushed '%s'\n", Dictionary[idVar].ToCStr());
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: DictLookup(%d) is out of bounds\n", idVar);
                                envArg->Push(GASValue());
                                if (verboseActionVar)
                                logVar.LogAction("-------------- pushed 0\n");
                            }
                        }
                        else if (typeVar == 0)
                        {

                            GASString strVar(envArg->CreateString((const char*) &bufferVar[3 + iVar]));
                            iVar += (SInt)strVar.GetSize() + 1;
                            envArg->Push(strVar);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed '%s'\n", strVar.ToCStr());
                        }
                        else if (typeVar == 1)
                        {

                            union {
                                Float F;
                                UInt32 I;
                            } uVar;
                            GCOMPILER_ASSERT(sizeof(uVar) == sizeof(uVar.I));

                            memcpy(&uVar.I, &bufferVar[3 + iVar], 4);
                            uVar.I = GByteUtil::LEToSystem(uVar.I);
                            iVar += 4;

                            envArg->Push(uVar.F);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed '%f'\n", uVar.F);
                        }
                        else if (typeVar == 2)
                        {
                            GASValue nullValueVar;
                            nullValueVar.SetNull();
                            envArg->Push(nullValueVar);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed NULL\n");
                        }
                        else if (typeVar == 3)
                        {
                            envArg->Push(GASValue());

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed UNDEFINED\n");
                        }
                        else if (typeVar == 5)
                        {
                            bool boolValVar = bufferVar[3 + iVar] ? true : false;
                            iVar++;

                            envArg->Push(boolValVar);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed %s\n", boolValVar ? "true" : "false");
                        }
                        else if (typeVar == 6)
                        {

#ifdef GFC_NO_DOUBLE
                            union
                            {
                                Float F;
                                UInt32 I;
                            } uVar;

                            SInt sign = (bufferVar[3 + iVar + 3] & 0x80) >> 7;
                            SInt expo = ((bufferVar[3 + iVar + 3] & 0x7f) << 4) + ((bufferVar[3 + iVar + 2] & 0xf0) >> 4);
                            SInt mant = ((bufferVar[3 + iVar + 2] & 0x0f) << 19) + (bufferVar[3 + iVar + 1] << 11) +
                            (bufferVar[3 + iVar + 0] << 3) + ((bufferVar[3 + iVar + 7] & 0xf8) >> 5);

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

                            envArg->Push((GASNumber)uVar.F);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed double %f\n", uVar.F);
#else
                            union {
                                double D;
                                UInt64 I;
                                struct {
                                    UInt32 Lo;
                                    UInt32 Hi;
                                } Sub;
                            } uVar;
                            GCOMPILER_ASSERT(sizeof(UInt32) == 4);
                            GCOMPILER_ASSERT(sizeof(uVar) == sizeof(uVar.I));

                            memcpy(&uVar.Sub.Hi, &bufferVar[3 + iVar], 4);
                            memcpy(&uVar.Sub.Lo, &bufferVar[3 + iVar + 4], 4);
                            uVar.I = GByteUtil::LEToSystem(uVar.I);
                            iVar += 8;

                            envArg->Push((GASNumber)uVar.D);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed double %f\n", uVar.D);
#endif
                        }
                        else if (typeVar == 7)
                        {

                            SInt32 valVar = bufferVar[3 + iVar]
                            | (bufferVar[3 + iVar + 1] << 8)
                            | (bufferVar[3 + iVar + 2] << 16)
                            | (bufferVar[3 + iVar + 3] << 24);
                            iVar += 4;

                            envArg->Push(valVar);

                            if (verboseActionVar)
                            logVar.LogAction("-------------- pushed int32 %d\n", (int)valVar);
                        }
                        else if (typeVar == 9)
                        {
                            UInt idVar = bufferVar[3 + iVar] | (bufferVar[4 + iVar] << 8);
                            iVar += 2;
                            if (idVar < Dictionary.size())
                            {
                                envArg->Push(Dictionary[idVar]);
                                if (verboseActionVar)
                                logVar.LogAction("-------------- pushed '%s'\n", Dictionary[idVar].ToCStr());
                            }
                            else
                            {
                                if (verboseActionErrorsVar)
                                logVar.LogScriptError("Error: DictLookup(%d) is out of bounds\n", idVar);
                                envArg->Push(GASValue());

                                if (verboseActionVar)
                                logVar.LogAction("-------------- pushed 0");
                            }
                        }

                    } while (iVar - pcVar < lengthVar);

                    break;
                }
                case 0x99:
                {
                    SInt16 offsetVar = bufferVar[pcVar + 3] | (SInt16(bufferVar[pcVar + 4]) << 8);
                    nextPcVar += offsetVar;

                    if (((UInt)nextPcVar) >= GetLength())
                    {

                        envArg->SetTarget(originalTargetVar);
                        if (verboseActionErrorsVar)
                        logVar.LogScriptError(" Error: Branch destination %d is out of action buffer bounds!\n",
                        nextPcVar);
                        return;
                    }
                    break;
                }
                case 0x9A:
                {
                    UByte methodVar = bufferVar[pcVar + 3];

                    GASString targetPathPtrVar(envArg->Top().ToString(envArg));
                    GASString urlPtrVar(envArg->Top1().ToString(envArg));

                    if (verboseActionVar)
                    logVar.LogAction("GetURL2 - path: %s  URL: %s", targetPathPtrVar.ToCStr(), urlPtrVar.ToCStr());

                    if (strncmp(urlPtrVar.ToCStr(), "FSCommand:", 10) == 0)
                    {
                        GFxFSCommandHandler *handlerVar =
                        originalTargetVar->GetMovieRoot()->pFSCommandHandler;
                        if (handlerVar)
                        {

                            handlerVar->Callback(envArg->GetTarget()->GetMovieRoot(),
                            urlPtrVar.ToCStr() + 10, targetPathPtrVar.ToCStr());
                        }
                    }
                    else
                    {
                        GFxLoadQueueEntry::LoadMethod loadMethodVar = GFxLoadQueueEntry::LM_None;
                        switch(methodVar & 3)
                        {
                            case 1: loadMethodVar = GFxLoadQueueEntry::LM_Get; break;
                            case 2: loadMethodVar = GFxLoadQueueEntry::LM_Post; break;
                        }

                        const char* tailVar = "";
                        int levelVar = GFxMovieRoot::ParseLevelName(
                        targetPathPtrVar.ToCStr(), &tailVar,
                        envArg->GetTarget()->IsCaseSensitive());
                        if (methodVar & 0x80)
                        {

                            envArg->GetMovieRoot()->AddVarLoadQueueEntry(targetPathPtrVar.ToCStr(), urlPtrVar.ToCStr(), loadMethodVar);
                        }
                        else if ((methodVar & 0x40) || ((levelVar != -1) && (*tailVar==0)))
                        {

                            envArg->GetMovieRoot()->AddLoadQueueEntry(targetPathPtrVar.ToCStr(), urlPtrVar.ToCStr(), envArg, loadMethodVar);
                        }
                        else
                        {

                        }

                    }
                    envArg->Drop2();
                    break;
                }

                case 0x9B:
                {
                    GASAsFunctionDef* funcDefVar = new GASAsFunctionDef (this, envArg, nextPcVar, withStackVar);

                    int iVar = pcVar;
                    iVar += 3;

                    GASString nameVar = envArg->CreateString((const char*) &bufferVar[iVar]);
                    iVar += (int)nameVar.GetSize() + 1;

                    int nargsVar = bufferVar[iVar] | (bufferVar[iVar + 1] << 8);
                    GASSERT((iVar + nargsVar*2) <= (int)GetLength());
                    iVar += 2;

                    for (int nVar = 0; nVar < nargsVar; nVar++)
                    {

                        GASString argstrVar(envArg->CreateString((const char*) &bufferVar[iVar]));
                        iVar += (int)funcDefVar->AddArg(0, argstrVar).Name.GetSize() + 1;
                    }

                    int lengthVar = bufferVar[iVar] | (bufferVar[iVar + 1] << 8);
                    iVar += 2;
                    funcDefVar->SetLength(lengthVar);

                    nextPcVar += lengthVar;

                    GPtr<GASFunctionObject> funcObjVar = *new GASCustomFunctionObject (envArg, funcDefVar);
                    GASFunctionRef funcRefVar (funcObjVar);
                    GASLocalFrame* localFrameVar = envArg->GetTopLocalFrame ();
                    if (localFrameVar)
                    {
                        funcRefVar.SetLocalFrame (localFrameVar);
                        localFrameVar->LocallyDeclaredFuncs.set(funcObjVar.GetPtr(), 0);
                    }
                    GASValue functionValueVar(funcRefVar);
                    if (!nameVar.IsEmpty())
                    {

                        envArg->GetTarget()->SetMemberRaw(envArg->GetSC(), nameVar, functionValueVar);

                    }

                    GPtr<GASFunctionProto> funcProtoVar = *new GASFunctionProto(envArg->GetSC(), envArg->GetPrototype(GASBuiltin_Object), funcRefVar, false);
                    funcRefVar->SetProtoAndCtor(envArg->GetSC(), envArg->GetPrototype(GASBuiltin_Function));
                    funcObjVar->SetMemberRaw(envArg->GetSC(), envArg->GetBuiltin(GASBuiltin_prototype), GASValue(funcProtoVar));

                    if (nameVar.IsEmpty())
                    {

                        envArg->Push(functionValueVar);
                    }
                    break;
                }

                case 0x9D:
                {
                    SInt16 offsetVar = bufferVar[pcVar + 3] | (SInt16(bufferVar[pcVar + 4]) << 8);

                    bool testVar = envArg->Top().ToBool(envArg);
                    envArg->Drop1();
                    if (testVar)
                    {
                        nextPcVar += offsetVar;

                        if (nextPcVar > stopPcVar)
                        {
                            if (verboseActionErrorsVar)
                            logVar.LogScriptError("Error: branch to offset %d - this section only runs to %d\n",
                            nextPcVar,
                            stopPcVar);
                        }
                    }
                    break;
                }
                case 0x9E:
                {

                    const GASValue& frameValueVar = envArg->Top();
                    GFxASCharacter* targetPtrVar = envArg->GetTarget();
                    GASSERT(targetPtrVar);
                    if (envArg->IsTargetValid())
                    {
                        UInt frameNumberVar = 0;

                        bool successVar = false;

                        if (frameValueVar.GetType() == GASValue::STRING)
                        {
                            GASString strVar(envArg->Top().ToString(envArg));
                            int mbLengthVar = strVar.GetLength();
                            int iVar;

                            for (iVar=0; iVar<mbLengthVar; iVar++)
                            {
                                if (strVar.GetCharAt(iVar) == ':')
                                {

                                    GASString targetStrVar(strVar.Substring(0, iVar));
                                    if ((targetPtrVar = envArg->FindTarget(targetStrVar))!=0)
                                    {
                                        if (iVar >= mbLengthVar)
                                        targetPtrVar = 0;
                                        else
                                        {

                                            strVar = strVar.Substring(iVar+1, mbLengthVar+1);
                                            break;
                                        }
                                    }
                                }
                            }

                            if (targetPtrVar && targetPtrVar->GetLabeledFrame(strVar.ToCStr(), &frameNumberVar))
                            successVar = true;
                        }
                        else if (frameValueVar.GetType() == GASValue::OBJECT)
                        {

                        }
                        else if (frameValueVar.IsNumber())
                        {

                            frameNumberVar = int(frameValueVar.ToNumber(envArg) - 1);
                            successVar = true;
                        }

                        if (successVar)
                        {
                            GFxSprite* spriteVar = targetPtrVar->ToSprite();
                            if (spriteVar)
                            spriteVar->CallFrameActions(frameNumberVar);
                        }
                        else if (verboseActionErrorsVar)
                        {
                            logVar.LogScriptError("Error: CallFrame('%s') - unknown frame\n", envArg->Top().ToString(envArg).ToCStr());
                        }
                        envArg->Drop1();
                    }

                    break;
                }

                case 0x9F:
                {

                    UByte optionFlagVar = bufferVar[pcVar + 3];
                    GFxMovie::PlayState stateVar = (optionFlagVar & 1) ?
                    GFxMovie::Playing : GFxMovie::Stopped;
                    SInt sceneOffsetVar = 0;

                    if (optionFlagVar & 0x2)
                    sceneOffsetVar = bufferVar[pcVar + 4] | (bufferVar[pcVar + 5] << 8);

                    GFxASCharacter* targetVar = envArg->GetTarget();
                    bool successVar = false;

                    if (envArg->Top().GetType() == GASValue::STRING)
                    {

                        GASString strVar(envArg->Top().ToString(envArg));
                        int mbLengthVar = strVar.GetLength();
                        int iVar;

                        for (iVar=0; iVar<mbLengthVar; iVar++)
                        {
                            if (strVar.GetCharAt(iVar) == ':')
                            {

                                GASString targetStrVar(strVar.Substring(0, iVar));
                                if ((targetVar = envArg->FindTarget(targetStrVar))!=0)
                                {
                                    if (iVar >= mbLengthVar)
                                    targetVar = 0;
                                    else
                                    {

                                        strVar = strVar.Substring(iVar+1, mbLengthVar+1);
                                        break;
                                    }
                                }
                            }
                        }

                        UInt frameNumberVar = 0;
                        if (targetVar && targetVar->GetLabeledFrame(strVar.ToCStr(), &frameNumberVar))
                        {

                            targetVar->GotoFrame(frameNumberVar + sceneOffsetVar);
                            successVar = true;
                        }

                    }
                    else if (envArg->Top().GetType() == GASValue::OBJECT)
                    {

                    }
                    else if (envArg->Top().IsNumber())
                    {

                        int frameNumberPtrVar = int(envArg->Top().ToNumber(envArg));
                        targetVar->GotoFrame(frameNumberPtrVar + sceneOffsetVar - 1);
                        successVar = true;
                    }

                    if (successVar)
                    targetVar->SetPlayState(stateVar);

                    envArg->Drop1();
                    break;
                }

            }
            pcVar = nextPcVar;
        }
        if (verboseActionVar)
        logVar.LogAction ("==== stack top index %d ====\n", envArg->GetTopIndex());
    }

    if (isOriginalTargetValidVar)
    envArg->SetTarget(originalTargetVar);
    else
    envArg->SetInvalidTarget(originalTargetVar);
    if (verboseActionVar)
    logVar.LogAction("\n");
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

bool GASEnvironment::GetMember(const GASString& varnameArg, GASValue* valArg) const
{
    return Variables.get_CaseCheck(varnameArg, valArg, IsCaseSensitive());
}
void GASEnvironment::SetMember(const GASString& varnameArg, const GASValue& valArg)
{
    Variables.set_CaseCheck(varnameArg, valArg, IsCaseSensitive());
}

bool GASEnvironment::DeleteMember(const GASString& nameArg)
{
    GASStringHash<GASValue>::const_iterator itVar = Variables.find_CaseCheck(nameArg, IsCaseSensitive());
    bool retValVar = (itVar != Variables.end());
    if (retValVar)
    Variables.remove_CaseCheck(nameArg, IsCaseSensitive());
    return retValVar;
}

void GASEnvironment::VisitMembers(GASObjectInterface::MemberVisitor *visitorArg, UInt visitFlagsArg) const
{
    GUNUSED(visitFlagsArg);
    GASStringHash<GASValue>::const_iterator itVar = Variables.begin();
    while(itVar != Variables.end())
    {
        visitorArg->Visit(itVar->first, itVar->second, 0);
        ++itVar;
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

GPtr<GASObject> GASEnvironment::OperatorNew(const GASFunctionRef& constructorArg, int nargsArg, int argsTopOffArg)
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

    newObjVar = *constructorArg->CreateNewObject(GetSC());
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

    return newObjVar;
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
    for (GASStringHash<GASValue>::iterator iterVar = Variables.begin (); iterVar != Variables.end (); ++iterVar)
    {

        GASValue& valueVar = iterVar->second;
        if (valueVar.IsFunction ())
        {
            valueVar.V.FunctionValue.SetLocalFrame(0);
        }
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

    Variables.resize(0);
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

// Out-of-line copies of inline members this unit compiles:
// FUNCTION: 0x00931870 GASEnvironment::Top1
// FUNCTION: 0x00982910 GASValue::IsPrimitive
