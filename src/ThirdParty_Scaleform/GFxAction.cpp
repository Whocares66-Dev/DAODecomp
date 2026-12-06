// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
// The action object of GFx 2.2.61 (exe 0x0092F920..0x009431C0), functions in exe order: the global context and
// its ActionScript globals, the disassembler and action logger, the key and super objects, the function-call
// frame, the header-inline COMDATs the object emits first, and GASActionBuffer::Execute. including GASEnvironment and
// GASActionBuffer.
#include "gfx/GFxASString.h"
#include "gfx/GASUnknown_00930C00.h"
#include "gfx/GASGlobalObject.h"
#include "gfx/GASLazyClassFactory.h"
#include "gfx/GFxAction.h"
#include "gfx/GFunctions.h"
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
#include "gfx/GASLoadVarsLoaderCtorFunction.h"
#include "gfx/GASSoundCtorFunction.h"
#include "gfx/GASColorCtorFunction.h"
#include "gfx/GASButtonCtorFunction.h"
#include "gfx/GASTextFieldCtorFunction.h"
#include "gfx/GASTransformCtorFunction.h"
#include "gfx/GASMatrixCtorFunction.h"
#include "gfx/GASRectangleCtorFunction.h"
#include "gfx/GASColorTransformCtorFunction.h"
#include "gfx/GASImeCtorFunction.h"
#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
#include "GFxASXmlNode.h"
#include "GFxASXml.h"
#endif
#endif
#include <stdio.h>
#include <stdlib.h>
#include "gfx/GFxObjectProto.h"
#include "GFxFSCommandHandler.h"
#include <math.h>
#include <string.h>
#include "gfx/GASKeyAsObject.h"
#include "gfx/GASMovieClipCtorFunction.h"
#include "gfx/GASDoAction.h"

#include "gfx/GFxValue.h"
#include "gfx/GFxObject.h"
#include <float.h>

unsigned int __cdecl gfc_sprintf(char *, unsigned int, const char *, ...);

#include "gfx/GRefCount.h"

// The Button and Sound constructor objects both use the same empty native callback.
// Shared ICF stub folded to 0x005BDCF0.
// FUNCTION: 0x005BDCF0
void EmptyNativeConstructor(const GASFnCall &)
{
}

// Instantiate the delegate's inline virtual methods for byte comparison.

// FUNCTION: 0x0092F920 GASString::operator<

// FUNCTION: 0x0092F970 GASString::operator>

// FUNCTION: 0x0092F9C0 GASString::CompareBuiltIn_CaseInsensitive

// FUNCTION: 0x0092F9F0 GASValue::TypesMatch

// FUNCTION: 0x0092FA20 GASValue::IsFunction

// FUNCTION: 0x0092FA40 GASValue::IsNumber

// FUNCTION: 0x0092FA60 GASValue::Sub

// FUNCTION: 0x0092FAB0 GASValue::Mul

// FUNCTION: 0x0092FB00 GASValue::Div

// FUNCTION: 0x0092FB50 GASValue::And

// FUNCTION: 0x0092FB90 GASValue::Or

// FUNCTION: 0x0092FBD0 GASValue::Xor

// FUNCTION: 0x0092FC10 GASValue::Shl

// FUNCTION: 0x0092FC50 GASValue::Asr

// FUNCTION: 0x0092FC90 GASValue::Lsr

// FUNCTION: 0x0092FCD0 GFxDisasm::Log

// FUNCTION: 0x0092FD00 GFxActionLogger::IsVerboseActionErrors

// FUNCTION: 0x0092FD40 GASStringContext::CreateString

// FUNCTION: 0x0092FD70 GASNumberUtil::IsPOSITIVE_INFINITY

// FUNCTION: 0x0092FDA0 GASNumberUtil::IsNEGATIVE_INFINITY

// FUNCTION: 0x0092FDD0
void GFxActionLogger::LogScriptError(const char *fmtArg, ...)
{
    va_list argListVar;
    va_start(argListVar, fmtArg);
    LogScriptMessageVarg(Log_ScriptError, fmtArg, argListVar);
    va_end(argListVar);
}

// FUNCTION: 0x0092FED0
void GFxActionLogger::LogScriptWarning(const char *fmtArg, ...)
{
    va_list argListVar;
    va_start(argListVar, fmtArg);
    LogScriptMessageVarg(Log_ScriptWarning, fmtArg, argListVar);
    va_end(argListVar);
}

#define MATH_WRAP_FUNC1(funcname)                                                                                      \
    void GAS_Math_##funcname(const GASFnCall &fnArg)                                                                   \
    {                                                                                                                  \
        GASNumber argVar = fnArg.Arg(0).ToNumber(fnArg.Env);                                                           \
        fnArg.Result->SetNumber((GASNumber)funcname(argVar));                                                          \
    }

// FUNCTION: 0x0092FFD0
MATH_WRAP_FUNC1(fabs);

// FUNCTION: 0x00930010 GAS_Math_acos

// FUNCTION: 0x00930060 GAS_Math_asin

// FUNCTION: 0x009300B0 GAS_Math_atan

MATH_WRAP_FUNC1(acos);

MATH_WRAP_FUNC1(asin);

MATH_WRAP_FUNC1(atan);

// FUNCTION: 0x00930100
MATH_WRAP_FUNC1(ceil);

// FUNCTION: 0x00930150 GAS_Math_cos

// Built-ins and template members emitted by this translation unit.
// FUNCTION: 0x009301A0 GAS_Math_exp

MATH_WRAP_FUNC1(cos);

MATH_WRAP_FUNC1(exp);

// FUNCTION: 0x009301F0
MATH_WRAP_FUNC1(floor);

// FUNCTION: 0x00930240 GAS_Math_log

// FUNCTION: 0x00930290 GAS_Math_sin

// FUNCTION: 0x009302E0 GAS_Math_sqrt

// FUNCTION: 0x00930330 GAS_Math_tan

#define MATH_WRAP_FUNC2_EXP(funcname, expr)                                                                            \
    void GAS_Math_##funcname(const GASFnCall &fnArg)                                                                   \
    {                                                                                                                  \
        GASNumber arg0Var = fnArg.Arg(0).ToNumber(fnArg.Env);                                                          \
        GASNumber arg1Var = fnArg.Arg(1).ToNumber(fnArg.Env);                                                          \
        fnArg.Result->SetNumber((GASNumber)(expr));                                                                    \
    }

// FUNCTION: 0x00930380
MATH_WRAP_FUNC2_EXP(atan2, (atan2(arg0Var, arg1Var)));

#ifdef GFC_OS_WIN32
#define snprintf _snprintf
#endif
#ifdef GFC_OS_WII
#pragma opt_usedef_mem_limit 250
#endif

// FUNCTION: 0x009303F0
MATH_WRAP_FUNC2_EXP(max, (arg0Var > arg1Var ? arg0Var : arg1Var));

// FUNCTION: 0x00930460
MATH_WRAP_FUNC2_EXP(min, (arg0Var < arg1Var ? arg0Var : arg1Var));

void GFxActionLogger::LogScriptMessage(const char *fmtArg, ...)
{
    va_list argListVar;
    va_start(argListVar, fmtArg);
    LogScriptMessageVarg(Log_ScriptMessage, fmtArg, argListVar);
    va_end(argListVar);
}

GINLINE void GFxActionLogger::LogDisasm(const unsigned char *instructionData)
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

bool GAS_Invoke(const GASValue &methodArg, GASValue *resultArg, GASObjectInterface *thisArg, GASEnvironment *envArg,
                int nargsArg, int firstArgBottomIndexArg)
{
    GASFunctionRef funcVar = methodArg.ToFunction();
    if (resultArg)
        resultArg->SetUndefined();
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

bool GAS_Invoke(const GASValue &methodArg, GASValue *resultArg, const GASValue &thisArg, GASEnvironment *envArg,
                int nargsArg, int firstArgBottomIndexArg)
{
    GASFunctionRef funcVar = methodArg.ToFunction();
    if (resultArg)
        resultArg->SetUndefined();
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

// FUNCTION: 0x009304D0
MATH_WRAP_FUNC2_EXP(pow, (pow(arg0Var, arg1Var)));

// FUNCTION: 0x00930540
void GAS_Math_round(const GASFnCall &fnArg)
{

    GASNumber arg0Var = fnArg.Arg(0).ToNumber(fnArg.Env);
    fnArg.Result->SetNumber((GASNumber)floor(arg0Var + 0.5f));
}

// FUNCTION: 0x009305A0
void GASKeyAsObject::KeyGetAscii(const GASFnCall &fnArg)
{
    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetInt(koVar->GetLastAsciiCode());
}

MATH_WRAP_FUNC1(log);

MATH_WRAP_FUNC1(sin);

MATH_WRAP_FUNC1(sqrt);

MATH_WRAP_FUNC1(tan);

// FUNCTION: 0x009305D0
void GASKeyAsObject::KeyGetCode(const GASFnCall &fnArg)
{
    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetInt(koVar->GetLastKeyCode());
}

// FUNCTION: 0x00930600 GAS_GlobalParseInt

// FUNCTION: 0x00930760 GAS_GlobalParseFloat

// FUNCTION: 0x009307F0 GAS_GlobalIfFrameLoaded

// FUNCTION: 0x00930870
void GAS_GlobalIsNaN(const GASFnCall &fnArg)
{

    if (fnArg.NArgs < 1)
        fnArg.Result->SetBool(true);
    else
        fnArg.Result->SetBool(GASNumberUtil::IsNaN(fnArg.Arg(0).ToNumber(fnArg.Env)));
}

// FUNCTION: 0x009308E0
void GAS_GlobalIsFinite(const GASFnCall &fnArg)
{

    if (fnArg.NArgs < 1)
        fnArg.Result->SetBool(false);
    else
    {
        GASNumber valVar = fnArg.Arg(0).ToNumber(fnArg.Env);

        if (GASNumberUtil::IsNaN(valVar) || GASNumberUtil::IsNEGATIVE_INFINITY(valVar) ||
            GASNumberUtil::IsPOSITIVE_INFINITY(valVar))
            fnArg.Result->SetBool(false);
        else
            fnArg.Result->SetBool(true);
    }
}

void GAS_Math_random(const GASFnCall &fnArg);

GASObject *GFxAction_CreateMathGlobalObject(GASStringContext *scArg)
{

    GASObject *mathVar = new GASObject;

    mathVar->SetConstMemberRaw(scArg, "E", (GASNumber)2.7182818284590452354);
    mathVar->SetConstMemberRaw(scArg, "LN2", (GASNumber)0.69314718055994530942);
    mathVar->SetConstMemberRaw(scArg, "LOG2E", (GASNumber)1.4426950408889634074);
    mathVar->SetConstMemberRaw(scArg, "LN10", (GASNumber)2.30258509299404568402);
    mathVar->SetConstMemberRaw(scArg, "LOG10E", (GASNumber)0.43429448190325182765);
    mathVar->SetConstMemberRaw(scArg, "PI", (GASNumber)3.14159265358979323846);
    mathVar->SetConstMemberRaw(scArg, "SQRT1_2", (GASNumber)0.7071067811865475244);
    mathVar->SetConstMemberRaw(scArg, "SQRT2", (GASNumber)1.4142135623730950488);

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

// FUNCTION: 0x009309B0
void GASGlobalContext::EscapeWithMask(const char *srcArg, UPInt lengthArg, GFxString *escapedStrArg,
                                      const UInt *escapeMaskArg)
{
    GASSERT(escapedStrArg);

    char bufVar[100];
    char *bufPtrVar = bufVar;
    char *const endpVar = bufPtrVar + sizeof(bufVar) - 1;

    for (UInt iVar = 0; iVar < lengthArg; ++iVar)
    {
        int chVar = (unsigned char)srcArg[iVar];
        if (bufPtrVar + 4 >= endpVar)
        {

            *bufPtrVar = '\0';
            *escapedStrArg += bufVar;
            bufPtrVar = bufVar;
        }
        if (chVar < 128 && (escapeMaskArg[chVar / 32] & (1u << (chVar % 32))))
        {
            *bufPtrVar++ = char(chVar);
        }
        else
        {
            *bufPtrVar++ = '%';
            *bufPtrVar++ = char(chVar / 16 + ((chVar / 16 <= 9) ? '0' : 'A' - 10));
            *bufPtrVar++ = char(chVar % 16 + ((chVar % 16 <= 9) ? '0' : 'A' - 10));
        }
    }

    *bufPtrVar = '\0';
    *escapedStrArg += bufVar;
}

// FUNCTION: 0x00930AD0 GASGlobalContext::Escape

// FUNCTION: 0x00930AF0 GASGlobalContext::EscapePath

// FUNCTION: 0x00930B10
void GASGlobalContext::Unescape(const char *srcArg, UPInt lengthArg, GFxString *unescapedStrArg)
{
    GASSERT(unescapedStrArg);

    char bufVar[100];
    const char *const endcstrVar = srcArg + lengthArg;
    char *bufPtrVar = bufVar;
    char *const endpVar = bufPtrVar + sizeof(bufVar) - 1;

    while (srcArg < endcstrVar)
    {
        int chVar = (unsigned char)*srcArg++;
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
                *bufPtrVar++ = char(fdVar * 16 + sdVar);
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

// FUNCTION: 0x00930BF0
void GASGlobalContext::InitStandardMembers()
{
    GFxASCharacter::InitStandardMembers(this);
}

// Defining the destructor emits the scalar deleting destructor for the vftable.
inline __declspec(noinline) GASEnvironment::~GASEnvironment()
{
}

// === FROM GASActionBuffer.cpp ===
// FUNCTION: 0x00930C00
GASUnknown_00930C00::GASUnknown_00930C00(GASEnvironment *env, GFxActionLogger *logger)
    : pEnv(env), pOldLogger(env->GetASLogger())
{
    env->SetASLogger(logger);
}

// Not file-static: Execute (0x0093DF70) pushes its argument.
void GAS_GlobalTrace(const GASFnCall &fnArg)
{
    // An object with a toString method is traced through it.
    GASObjectInterface *pobj = fnArg.Arg(0).ToObjectInterface(fnArg.Env);
    if (pobj)
    {
        GASValue method;
        if (pobj->GetMemberRaw(fnArg.Env->GetSC(), fnArg.Env->GetBuiltin(GASBuiltin_toString), &method) &&
            method.IsFunction())
        {
            GASValue result;
            GAS_Invoke0(method, &result, pobj, fnArg.Env);
            GASString text = result.ToString(fnArg.Env);
            fnArg.LogScriptMessage("%s\n", text.ToCStr());
            return;
        }
    }

    // Otherwise the string value, carriage returns turned into new lines and cut at 2000 bytes.
    char buffer[2000];
    GASString text = fnArg.Arg(0).ToString(fnArg.Env);
    UPInt length = (text.GetSize() < sizeof(buffer)) ? text.GetSize() : sizeof(buffer) - 1;
    strncpy_s(buffer, sizeof(buffer), text.ToCStr(), length);
    buffer[length] = 0;
    for (char *p = buffer; *p; ++p)
    {
        if (*p == '\r')
            *p = '\n';
    }
    if (text.GetSize() < sizeof(buffer))
        fnArg.LogScriptMessage("%s\n", buffer);
    else
        fnArg.LogScriptMessage("%s ...<truncated>\n", buffer);
}

void GAS_GlobalParseInt(const GASFnCall &fnArg)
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

    const char *startVar = strVar.ToCStr() + offsetVar;
    char *stopVar = 0;
    long resultVar = strtol(strVar.ToCStr() + offsetVar, &stopVar, radixVar);

    if (startVar != stopVar || radixVar == 8)
        fnArg.Result->SetInt(resultVar);
    else
        fnArg.Result->SetNumber(GASNumberUtil::NaN());
}

void GAS_GlobalParseFloat(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
        return;

    GASString sa0Var(fnArg.Arg(0).ToString(fnArg.Env));
    const char *startVar = sa0Var.ToCStr();
    char *stopVar = 0;
    GASNumber resultVar = (GASNumber)strtod(sa0Var.ToCStr(), &stopVar);

    fnArg.Result->SetNumber((startVar != stopVar) ? resultVar : GASNumberUtil::NaN());
}

void GAS_GlobalIfFrameLoaded(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
        return;

    fnArg.Result->SetBool(false);

    GFxSprite *spriteVar = NULL;
    if (fnArg.ThisPtr == NULL)
        spriteVar = (GFxSprite *)fnArg.Env->GetTarget();
    else if (fnArg.ThisPtr->IsSprite())
        spriteVar = (GFxSprite *)fnArg.ThisPtr;

    if (spriteVar)
    {

        SInt frameVar = fnArg.Arg(0).ToInt32(fnArg.Env);
        if (frameVar < (SInt)spriteVar->GetLoadingFrame())
            fnArg.Result->SetBool(true);
    }
}

// Restores the saved ActionScript logger on the environment.
// FUNCTION: 0x00930C20
GASUnknown_00930C00::~GASUnknown_00930C00()
{
    pEnv->SetASLogger(pOldLogger);
}

// FUNCTION: 0x00930C50
void GASEnvironment::SetTarget(GFxASCharacter *targetArg)
{
    Target = targetArg;
    IsInvalidTarget = false;
    StringContext.UpdateVersion(targetArg->GetVersion());
}

// FUNCTION: 0x00930C70
void GASEnvironment::SetInvalidTarget(GFxASCharacter *targetArg)
{
    Target = targetArg;
    IsInvalidTarget = true;
    StringContext.UpdateVersion(targetArg->GetVersion());
}

// === FROM GASEnvironment.cpp ===
// FUNCTION: 0x00930C90
void GASEnvironment::SetTargetOnConstruct(GFxASCharacter *target)
{
    SetTarget(target);
    StringContext.pContext = target->GetGC();
}

// FUNCTION: 0x00930CC0
GFxLog *GASEnvironment::GetLog() const
{
    return Target->GetLog();
}

// FUNCTION: 0x00930CD0
bool GASEnvironment::IsVerboseAction() const
{
    return Target->GetMovieRoot()->VerboseAction;
}

// FUNCTION: 0x00930CF0
bool GASEnvironment::IsVerboseActionErrors() const
{
    return !Target->GetMovieRoot()->SuppressActionErrors;
}

void GAS_ASnativeMouseButtonStates(const GASFnCall &fnArg);

void GAS_GlobalASnative(const GASFnCall &fnArg)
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

// FUNCTION: 0x00930D10
GFxMovieRoot *GASEnvironment::GetMovieRoot() const
{
    return Target->GetMovieRoot();
}

// FUNCTION: 0x00930D20 GASEnvironment::IsPath

// FUNCTION: 0x00930D80
static const char *GAS_NextSlashOrDot(const char *wordArg)
{
    for (const char *pVar = wordArg; *pVar; pVar++)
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

// FUNCTION: 0x00930DB0
static bool GAS_IsRelativePathToken(GASStringContext *scArg, const GASString &athComponentArg)
{

    return (scArg->GetBuiltin(GASBuiltin_dotdot_) == athComponentArg ||
            scArg->GetBuiltin(GASBuiltin__parent).CompareBuiltIn_CaseCheck(athComponentArg, scArg->IsCaseSensitive()));
}

void GASGlobalContext::EscapePath(const char *srcArg, UPInt lengthArg, GFxString *escapedStrArg)
{

    static const UInt mask[] = {0x00000000, 0x07FFC000, 0x17FFFFFE, 0x07FFFFFE};
    EscapeWithMask(srcArg, lengthArg, escapedStrArg, mask);
}

// FUNCTION: 0x00930E00
GASBuiltinType GFxEventId::GetFunctionNameBuiltinType() const
{

    static GASBuiltinType functionTypes[Event_COUNT] = {
        GASBuiltin_INVALID,     GASBuiltin_onLoad,           GASBuiltin_onEnterFrame,   GASBuiltin_onUnload,
        GASBuiltin_onMouseMove, GASBuiltin_onMouseDown,      GASBuiltin_onMouseUp,      GASBuiltin_onKeyDown,
        GASBuiltin_onKeyUp,     GASBuiltin_onData,           GASBuiltin_ainitializea_,  GASBuiltin_onPress,
        GASBuiltin_onRelease,   GASBuiltin_onReleaseOutside, GASBuiltin_onRollOver,     GASBuiltin_onRollOut,
        GASBuiltin_onDragOver,  GASBuiltin_onDragOut,        GASBuiltin_akeyPressa_,    GASBuiltin_aconstructa_,

        GASBuiltin_onLoadStart, GASBuiltin_onLoadError,      GASBuiltin_onLoadProgress, GASBuiltin_onLoadInit,

        GASBuiltin_onSockClose, GASBuiltin_onSockConnect,    GASBuiltin_onSockData,     GASBuiltin_onSockXML,

        GASBuiltin_onXMLLoad,   GASBuiltin_onXMLData,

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

// FUNCTION: 0x00930FB0
GASString GFxEventId::GetFunctionName(GASStringContext *scArg) const
{
    return scArg->GetBuiltin(GetFunctionNameBuiltinType());
}

void GAS_GlobalUnescape(const GASFnCall &fnArg)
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

void GAS_GlobalEscapeSpecialHTML(const GASFnCall &fnArg)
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

void GAS_GlobalUnescapeSpecialHTML(const GASFnCall &fnArg)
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

// FUNCTION: 0x00930FD0
int GFxEventId::ConvertToButtonKeyCode() const
{
    int kcVar = 0;

    switch (KeyCode)
    {
    case GFxKey::Left:
        kcVar = 1;
        break;
    case GFxKey::Right:
        kcVar = 2;
        break;
    case GFxKey::Home:
        kcVar = 3;
        break;
    case GFxKey::End:
        kcVar = 4;
        break;
    case GFxKey::Insert:
        kcVar = 5;
        break;
    case GFxKey::Delete:
        kcVar = 6;
        break;
    case GFxKey::Backspace:
        kcVar = 8;
        break;
    case GFxKey::Return:
        kcVar = 13;
        break;
    case GFxKey::Up:
        kcVar = 14;
        break;
    case GFxKey::Down:
        kcVar = 15;
        break;
    case GFxKey::PageUp:
        kcVar = 16;
        break;
    case GFxKey::PageDown:
        kcVar = 17;
        break;
    case GFxKey::Tab:
        kcVar = 18;
        break;
    case GFxKey::Escape:
        kcVar = 19;
        break;
    default:
        if (AsciiCode >= 32)
            kcVar = AsciiCode;
    }
    return kcVar;
}

// FUNCTION: 0x009310B0
void GFxDisasm::LogDisasm(const unsigned char *instructionDataArg)
{
    enum ArgFormatType
    {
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
        const char *Instruction;

        ArgFormatType ArgFormat;
    };

    static GASInstInfo InstructionTable[] = {{0x04, "next_frame", ARG_NONE},
                                             {0x05, "prev_frame", ARG_NONE},
                                             {0x06, "play", ARG_NONE},
                                             {0x07, "stop", ARG_NONE},
                                             {0x08, "toggle_qlty", ARG_NONE},
                                             {0x09, "stop_sounds", ARG_NONE},
                                             {0x0A, "add", ARG_NONE},
                                             {0x0B, "sub", ARG_NONE},
                                             {0x0C, "mul", ARG_NONE},
                                             {0x0D, "div", ARG_NONE},
                                             {0x0E, "equ", ARG_NONE},
                                             {0x0F, "lt", ARG_NONE},
                                             {0x10, "and", ARG_NONE},
                                             {0x11, "or", ARG_NONE},
                                             {0x12, "not", ARG_NONE},
                                             {0x13, "str_eq", ARG_NONE},
                                             {0x14, "str_len", ARG_NONE},
                                             {0x15, "substr", ARG_NONE},
                                             {0x17, "pop", ARG_NONE},
                                             {0x18, "floor", ARG_NONE},
                                             {0x1C, "get_var", ARG_NONE},
                                             {0x1D, "set_var", ARG_NONE},
                                             {0x20, "set_target2", ARG_NONE},
                                             {0x21, "str_cat", ARG_NONE},
                                             {0x22, "get_prop", ARG_NONE},
                                             {0x23, "set_prop", ARG_NONE},
                                             {0x24, "dup_sprite", ARG_NONE},
                                             {0x25, "rem_sprite", ARG_NONE},
                                             {0x26, "trace", ARG_NONE},
                                             {0x27, "start_drag", ARG_NONE},
                                             {0x28, "stop_drag", ARG_NONE},
                                             {0x29, "str_lt", ARG_NONE},
                                             {0x2A, "throw", ARG_NONE},
                                             {0x2B, "cast_object", ARG_NONE},
                                             {0x2C, "implements", ARG_NONE},
                                             {0x30, "random", ARG_NONE},
                                             {0x31, "mb_length", ARG_NONE},
                                             {0x32, "ord", ARG_NONE},
                                             {0x33, "chr", ARG_NONE},
                                             {0x34, "get_timer", ARG_NONE},
                                             {0x35, "substr_mb", ARG_NONE},
                                             {0x36, "ord_mb", ARG_NONE},
                                             {0x37, "chr_mb", ARG_NONE},
                                             {0x3A, "delete", ARG_NONE},
                                             {0x3B, "delete2", ARG_STR},
                                             {0x3C, "set_local", ARG_NONE},
                                             {0x3D, "call_func", ARG_NONE},
                                             {0x3E, "return", ARG_NONE},
                                             {0x3F, "mod", ARG_NONE},
                                             {0x40, "new", ARG_NONE},
                                             {0x41, "decl_local", ARG_NONE},
                                             {0x42, "decl_array", ARG_NONE},
                                             {0x43, "decl_obj", ARG_NONE},
                                             {0x44, "type_of", ARG_NONE},
                                             {0x45, "get_target", ARG_NONE},
                                             {0x46, "enumerate", ARG_NONE},
                                             {0x47, "add_t", ARG_NONE},
                                             {0x48, "lt_t", ARG_NONE},
                                             {0x49, "eq_t", ARG_NONE},
                                             {0x4A, "number", ARG_NONE},
                                             {0x4B, "string", ARG_NONE},
                                             {0x4C, "dup", ARG_NONE},
                                             {0x4D, "swap", ARG_NONE},
                                             {0x4E, "get_member", ARG_NONE},
                                             {0x4F, "set_member", ARG_NONE},
                                             {0x50, "inc", ARG_NONE},
                                             {0x51, "dec", ARG_NONE},
                                             {0x52, "call_method", ARG_NONE},
                                             {0x53, "new_method", ARG_NONE},
                                             {0x54, "is_inst_of", ARG_NONE},
                                             {0x55, "enum_object", ARG_NONE},
                                             {0x60, "bit_and", ARG_NONE},
                                             {0x61, "bit_or", ARG_NONE},
                                             {0x62, "bit_xor", ARG_NONE},
                                             {0x63, "shl", ARG_NONE},
                                             {0x64, "asr", ARG_NONE},
                                             {0x65, "lsr", ARG_NONE},
                                             {0x66, "eq_strict", ARG_NONE},
                                             {0x67, "gt_t", ARG_NONE},
                                             {0x68, "gt_str", ARG_NONE},
                                             {0x69, "extends", ARG_NONE},

                                             {0x81, "goto_frame", ARG_U16},
                                             {0x83, "get_url", ARG_STR},
                                             {0x87, "store_register", ARG_U8},
                                             {0x88, "decl_dict", ARG_DECL_DICT},
                                             {0x8A, "wait_for_frame", ARG_HEX},
                                             {0x8B, "set_target", ARG_STR},
                                             {0x8C, "goto_frame_lbl", ARG_STR},
                                             {0x8D, "wait_for_fr_exp", ARG_HEX},
                                             {0x8E, "function2", ARG_FUNCTION2},
                                             {0x8F, "try", ARG_HEX},
                                             {0x94, "with", ARG_U16},
                                             {0x96, "push_data", ARG_PUSH_DATA},
                                             {0x99, "goto", ARG_S16},
                                             {0x9A, "get_url2", ARG_HEX},
                                             {0x9B, "function", ARG_FUNCTION},
                                             {0x9D, "branch_if_true", ARG_S16},
                                             {0x9E, "call_frame", ARG_HEX},
                                             {0x9F, "goto_frame_exp", ARG_HEX},
                                             {0x00, "<end>", ARG_NONE}};

    int actionId = instructionDataArg[0];
    GASInstInfo *infoVar = NULL;

    for (int iVar = 0;; iVar++)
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
            if (valVar & 0x8000)
                valVar |= ~0x7FFF;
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
                    union {
                        Float F;
                        UInt32 I;
                    } uVar;

                    SInt sign = (instructionDataArg[3 + iVar + 3] & 0x80) >> 7;
                    SInt expo = ((instructionDataArg[3 + iVar + 3] & 0x7f) << 4) +
                                ((instructionDataArg[3 + iVar + 2] & 0xf0) >> 4);
                    SInt mant = ((instructionDataArg[3 + iVar + 2] & 0x0f) << 19) +
                                (instructionDataArg[3 + iVar + 1] << 11) + (instructionDataArg[3 + iVar + 0] << 3) +
                                ((instructionDataArg[3 + iVar + 7] & 0xf8) >> 5);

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
                        struct
                        {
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

                    SInt32 valVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8) |
                                    (instructionDataArg[3 + iVar + 2] << 16) | (instructionDataArg[3 + iVar + 3] << 24);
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
            const char *functionNameVar = (const char *)&instructionDataArg[3 + iVar];
            iVar += (int)strlen(functionNameVar) + 1;

            int argCountVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            int regCountVar = instructionDataArg[3 + iVar];
            iVar++;

            Log("\n\t\tname = '%s', ArgCount = %d, RegCount = %d\n", functionNameVar, argCountVar, regCountVar);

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
                int(reloadGlobalVar), int(reloadParentVar), int(reloadRootVar), int(suppressSuperVar),
                int(reloadSuperVar), int(suppressArgsVar), int(reloadArgsVar), int(suppressThisVar),
                int(reloadThisVar));

            for (int argiVar = 0; argiVar < argCountVar; argiVar++)
            {
                int argRegisterVar = instructionDataArg[3 + iVar];
                iVar++;
                const char *argNameVar = (const char *)&instructionDataArg[3 + iVar];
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
            const char *functionNameVar = (const char *)&instructionDataArg[3 + iVar];
            iVar += (int)strlen(functionNameVar) + 1;

            int argCountVar = instructionDataArg[3 + iVar] | (instructionDataArg[3 + iVar + 1] << 8);
            iVar += 2;

            Log("\n\t\tname = '%s', ArgCount = %d\n", functionNameVar, argCountVar);

            for (int argiVar = 0; argiVar < argCountVar; argiVar++)
            {
                const char *argNameVar = (const char *)&instructionDataArg[3 + iVar];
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

void GAS_GetIMECandidateListStyle(const GASFnCall &fnArg)
{
    GFxASCharacter *const originalTargetVar = fnArg.Env->GetTarget();
    GFxMovieRoot *rootVar = originalTargetVar->GetMovieRoot();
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

// FUNCTION: 0x00931680 GASFnCall::GASFnCall

// FUNCTION: 0x009316C0 GASFnCall::GASFnCall

// FUNCTION: 0x00931740 GASFnCall::~GASFnCall

void GASGlobalContext::Escape(const char *srcArg, UPInt lengthArg, GFxString *escapedStrArg)
{

    static const UInt mask[] = {0x00000000, 0x03FF0000, 0x07FFFFFE, 0x07FFFFFE};
    EscapeWithMask(srcArg, lengthArg, escapedStrArg, mask);
}

// FUNCTION: 0x00931790 GFxLogBase<GASFnCall>::`scalar deleting destructor'

// FUNCTION: 0x009317B0
void GASObjectInterface::Set__constructor__(GASStringContext *context, const GASFunctionRef &constructor)
{
    SetMemberRaw(context, context->GetBuiltin(GASBuiltin___constructor__), GASValue(constructor),
                 GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete);
}

void FUN_009CC4C0(const GASFnCall &fn);

void FUN_00965C20(const GASFnCall &);

// FUNCTION: 0x00931810
GASFunctionRef GASObjectInterface::Get_constructor(GASStringContext *context)
{
    GASValue value;
    if (GetMemberRaw(context, context->GetBuiltin(GASBuiltin_constructor), &value))
        return value.ToFunction(0);
    return 0;
}

// FUNCTION: 0x00931870 GASEnvironment::Top1

void GAS_GlobalEscape(const GASFnCall &fnArg)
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

// FUNCTION: 0x00931880 GFxSprite::GetFrameCount

void FUN_009CC4C0(const GASFnCall &);

// FUNCTION: 0x00931890
UInt32 GAS_GetRandomNumber(GFxMovieRoot *proot)
{
    struct StringData
    {
        UPInt Size;
        UPInt BuffSize;
        volatile SInt32 RefCount;
        char Data[1];
    };
    struct TestStream : public GFxState
    {
        UInt32 TestStatus;
        virtual void GetParameter(const char *paramName, GFxString *pstr) = 0;
        virtual void SetParameter(const char *paramName, const char *pstr) = 0;
    };
    char buf[64];
    TestStream *ts = static_cast<TestStream *>(proot->GetStateAddRef(static_cast<GFxState::StateType>(32)));
    if (ts)
    {
        ts->Release();
        if (!ts->TestStatus)
        {
            UInt32 res = GFxRandom::NextRandom();
            gfc_sprintf(buf, sizeof(buf), "%d", res);
            ts->SetParameter("random", buf);
            return res;
        }
        StringData *strData;
        ::new (&strData) GFxString();
        ts->GetParameter("random", reinterpret_cast<GFxString *>(&strData));
        UInt32 res = strtoul(strData->Data, NULL, 10);
        StringData *ptr = strData;
        if (GAtomicOps<SInt32>::ExchangeAdd_NoSync(&ptr->RefCount, -1) - 1)
            return res;
        GFREE(ptr);
        return res;
    }
    return GFxRandom::NextRandom();
}

// FUNCTION: 0x00931990
void GAS_Math_random(const GASFnCall &fnArg)
{
    GASNumber numberVar = GAS_GetRandomNumber(fnArg.Env->GetMovieRoot()) / double(UInt32(0xFFFFFFFF));
    fnArg.Result->SetNumber(numberVar);
}

GASString GASGlobalContext::FindClassName(GASStringContext *scArg, GASObjectInterface *iobjArg)
{
    if (iobjArg)
    {
        GASObject *objVar;
        if (iobjArg->IsASCharacter())
            objVar = static_cast<GFxASCharacter *>(iobjArg)->GetASObject();
        else
            objVar = static_cast<GASObject *>(iobjArg);

        GASObject::MemberHash::const_iterator itVar = pGlobal->Members.begin();

        for (; itVar != pGlobal->Members.end(); ++itVar)
        {
            const GASString &nmVar = itVar->first;
            const GASMember &mVar = itVar->second;
            const GASValue &valVar = mVar.Value;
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

// FUNCTION: 0x009319F0 GFxAction_CreateMathGlobalObject

// FUNCTION: 0x00932040
void GAS_ASnativeMouseButtonStates(const GASFnCall &fnArg)
{
    if (fnArg.NArgs >= 1)
    {
        UInt maskVar = fnArg.Arg(0).ToUInt32(fnArg.Env);
        fnArg.Result->SetBool((fnArg.Env->GetMovieRoot()->GetMouseState(0)->GetButtonsState() & maskVar) == maskVar);
    }
}

// FUNCTION: 0x009320A0 GAS_GlobalASnative

// FUNCTION: 0x00932160 GAS_GlobalEscape

bool GASGlobalContext::RegisterClass(GASStringContext *scArg, const GASString &classNameArg,
                                     const GASFunctionRef &ctorFunctionArg)
{
    RegisteredClasses.set_CaseCheck(classNameArg, ctorFunctionArg, scArg->IsCaseSensitive());
    return true;
}

bool GASGlobalContext::UnregisterClass(GASStringContext *scArg, const GASString &classNameArg)
{
    if (RegisteredClasses.get_CaseCheck(classNameArg, scArg->IsCaseSensitive()) == 0)
        return false;
    RegisteredClasses.remove_CaseCheck(classNameArg, scArg->IsCaseSensitive());
    return true;
}

bool GASGlobalContext::FindRegisteredClass(GASStringContext *scArg, const GASString &classNameArg,
                                           GASFunctionRef *ctorFunctionArg)
{

    const GASFunctionRef *ctorVar = RegisteredClasses.get_CaseCheck(classNameArg, scArg->IsCaseSensitive());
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

// FUNCTION: 0x00932240 GAS_GlobalUnescape

// FUNCTION: 0x00932320 GAS_GlobalEscapeSpecialHTML

// FUNCTION: 0x00932410 GAS_GlobalUnescapeSpecialHTML

// FUNCTION: 0x00932500
void GAS_GlobalIMECommand(const GASFnCall &fnArg)
{
    if (fnArg.NArgs >= 2)
    {
        GFxASCharacter *const originalTargetVar = fnArg.Env->GetTarget();
        GFxMovieRoot *rootVar = originalTargetVar->GetMovieRoot();
        GPtr<GFxIMEManager> imeMgrVar = rootVar->GetIMEManager();
        if (imeMgrVar)
        {
            imeMgrVar->IMECommand(rootVar, fnArg.Arg(0).ToString(fnArg.Env).ToCStr(),
                                  fnArg.Arg(1).ToString(fnArg.Env).ToCStr());
        }
    }
}

// FUNCTION: 0x009325D0
void GAS_SetIMECandidateListStyle(const GASFnCall &fnArg)
{

    if (fnArg.NArgs >= 1)
    {
        GFxASCharacter *const originalTargetVar = fnArg.Env->GetTarget();
        GFxMovieRoot *rootVar = originalTargetVar->GetMovieRoot();
        GPtr<GFxIMEManager> imeMgrVar = rootVar->GetIMEManager();
        if (imeMgrVar)
        {
            GPtr<GASObject> objVar = fnArg.Arg(0).ToObject(fnArg.Env);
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

// FUNCTION: 0x00932C80 GAS_GetIMECandidateListStyle

// showLanguageBar(path): the IME manager loads and shows its language bar movie.
// FUNCTION: 0x009330D0
void GAS_ShowLanguageBar(const GASFnCall &fnArg)
{
    if (fnArg.NArgs >= 1)
    {
        GPtr<GFxIMEManager> pimeManager = fnArg.Env->GetTarget()->GetMovieRoot()->GetIMEManager();
        if (pimeManager)
        {
            GASString path = fnArg.Arg(0).ToString(fnArg.Env);
            pimeManager->ShowLanguageBar(path.ToCStr());
        }
    }
}

// System.IME.showStatusWindow(): the IME manager loads and shows its status window.
// FUNCTION: 0x00933150
void GAS_ShowStatusWindow(const GASFnCall &fnArg)
{
    GPtr<GFxIMEManager> pimeManager = fnArg.Env->GetTarget()->GetMovieRoot()->GetIMEManager();
    if (pimeManager)
        pimeManager->ShowStatusWindow();
}

// getInputLanguage(): the IME manager's current input language, "UNKNOWN" without one.
// FUNCTION: 0x00933190
void GAS_GetInputLanguage(const GASFnCall &fnArg)
{
    if (fnArg.Env)
    {
        GPtr<GFxIMEManager> pimeManager = fnArg.Env->GetMovieRoot()->GetIMEManager();
        GASString language = fnArg.Env->GetGC()->GetStringManager()->CreateConstString("UNKNOWN", 7);
        if (pimeManager)
            language = pimeManager->GetInputLanguage().ToCStr();
        fnArg.Result->SetString(language);
    }
}

// FUNCTION: 0x009332A0 `GASGlobalContext::GASGlobalContext'::`2'::MemberVisitor::Visit

// FUNCTION: 0x00933300 GASDoAction::`scalar deleting destructor'

// FUNCTION: 0x00933330 GASWithStackEntry::GASWithStackEntry

// FUNCTION: 0x00933370 GASWithStackEntry::GASWithStackEntry

GASObject *GASWithStackEntry::GetObject() const
{
    return IsObject ? static_cast<GASObject *>(pObjectOrChar.GetPtr()) : 0;
}

GFxASCharacter *GASWithStackEntry::GetCharacter() const
{
    return IsObject ? 0 : static_cast<GFxASCharacter *>(pObjectOrChar.GetPtr());
}

// FUNCTION: 0x009333B0
GASObjectInterface *GASWithStackEntry::GetObjectInterface() const
{
    return IsObject ? (GASObjectInterface *)static_cast<GASObject *>(pObjectOrChar.GetPtr())
                    : (GASObjectInterface *)static_cast<GFxASCharacter *>(pObjectOrChar.GetPtr());
}

// FUNCTION: 0x009333D0
void GASEnvironment::LogScriptError(const char *format, ...) const
{
    va_list args;
    va_start(args, format);
    if (pASLogger)
    {
        if (pASLogger->GetLog())
            pASLogger->LogScriptMessageVarg(Log_ScriptError, format, args);
    }
    else if (GetLog())
        GetLog()->LogMessageVarg(Log_ScriptError, format, args);
    va_end(args);
}

// FUNCTION: 0x00933510
void GASEnvironment::LogScriptWarning(const char *format, ...) const
{
    va_list args;
    va_start(args, format);
    if (pASLogger)
    {
        if (pASLogger->GetLog())
            pASLogger->LogScriptMessageVarg(Log_ScriptWarning, format, args);
    }
    else if (GetLog())
        GetLog()->LogMessageVarg(Log_ScriptWarning, format, args);
    va_end(args);
}

// FUNCTION: 0x00933650
bool GASEnvironment::GetVariable(const GetVarParams *pparams) const
{
    if (!pparams->pVarName->IsNotPath() && IsPath(*pparams->pVarName))
    {
        GASValue owner;
        GetVarParams params;
        params.pVarName = pparams->pVarName;
        params.pResult = pparams->pResult;
        params.pWithStack = pparams->pWithStack;
        params.ppLastTarget = pparams->ppLastTarget;
        params.pOwner = &owner;
        params.ExcludeFlags = pparams->ExcludeFlags;
        bool retVal = FindVariable(&params, false, 0);
        if (owner.IsUndefined())
        {
            if (!(pparams->ExcludeFlags & NoLogOutput))
                LogScriptError("Error: GetVariable failed: can't resolve the path \"%s\"\n",
                               pparams->pVarName->ToCStr());
            retVal = false;
        }
        else if (pparams->pOwner)
        {
            *pparams->pOwner = owner;
        }
        return retVal;
    }
    return GetVariableRaw(pparams);
}

// FUNCTION: 0x00933730
bool GASEnvironment::FindOwnerOfMember(const GASString &varnameArg, GASValue *resultArg,
                                       const GTL::garray<GASWithStackEntry> *withStackArg) const
{
    GASSERT(strchr(varnameArg.ToCStr(), ':') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '/') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '.') == NULL);

    if (!resultArg)
        return false;

    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();
            if (objVar && objVar->HasMember(GetSC(), varnameArg, false))
            {

                if (objVar->IsASCharacter())
                    resultArg->SetAsCharacter((GFxASCharacter *)objVar);
                else
                    resultArg->SetAsObject((GASObject *)objVar);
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

    GASObject *globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->HasMember(GetSC(), varnameArg, false))
    {
        resultArg->SetAsObject(globalVar);
        return true;
    }
    return false;
}

// FUNCTION: 0x00933850
GASLocalFrame *GASEnvironment::GetTopLocalFrame(int offset) const
{
    int count = LocalFrames.size() - offset;
    if (count)
        return LocalFrames[count - 1];
    return 0;
}

// FUNCTION: 0x00933870 GASEnvironment::ParsePath

// FUNCTION: 0x009339B0 StringTokenizer::NextToken

// FUNCTION: 0x00933A40
GASFunctionRef GASEnvironment::GetConstructor(GASBuiltinType classNameArg)
{
    GASValue ctorVar;
    if (GetGC()->pGlobal->GetMemberRaw(GetSC(), GetBuiltin(classNameArg), &ctorVar) && ctorVar.IsFunction())
    {
        return ctorVar.ToFunction(this);
    }
    return 0;
}

// FUNCTION: 0x00933AC0 std::ghash_set::const_iterator::operator++

// FUNCTION: 0x00933BA0 std::ghash_set<RecursionDescr>::clear

// FUNCTION: 0x00933BE0 GFxLogBase<GASFnCall>::LogScriptMessage

// FUNCTION: 0x00933C10 GFxLogBase<GFxActionLogger>::LogAction

GASWithStackEntry::GASWithStackEntry(GASObject *objArg, int endArg)
{
    pObjectOrChar = static_cast<GRefCountBase<GASObject> *>(objArg);
    IsObject = 1;
    BlockEndPc = endArg;
}

// FUNCTION: 0x00933C40 GFxLogBase<GASEnvironment>::LogError

// FUNCTION: 0x00933C70 GFxLogBase<GASEnvironment>::LogAction

// FUNCTION: 0x00933CB0 GFxLogBase<GFxStream>::LogParseAction

// FUNCTION: 0x00933CF0 GFxLogBase<GFxLoadProcess>::LogParseAction

// FUNCTION: 0x00933D40 std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf>

GASWithStackEntry::GASWithStackEntry(GFxASCharacter *characterArg, int endArg)
{
    pObjectOrChar = static_cast<GRefCountBase<GFxCharacter> *>(characterArg);
    IsObject = 0;
    BlockEndPc = endArg;
}

// FUNCTION: 0x00933D90 GASEnvironment::Top

GINLINE bool GASEnvironment::FindVariable(const GASString &path, GASValue *presult,
                                          const GTL::garray<GASWithStackEntry> *pwithStack,
                                          GFxASCharacter **pplastTarget, GASValue *powner, bool onlyTargets,
                                          GASString *varName) const
{
    GetVarParams params;
    params.pVarName = &path;
    params.pResult = presult;
    params.pWithStack = pwithStack;
    params.ppLastTarget = pplastTarget;
    params.pOwner = powner;
    params.ExcludeFlags = 0;
    return FindVariable(&params, onlyTargets, varName);
}

// FUNCTION: 0x00933DD0
const GASValue *GASLocalFrame::GetArg(int index) const
{
    return &CallEnv->Bottom(CallFirstArgBottomIndex - index);
}

// FUNCTION: 0x00933E20 GASSuperObject::SetAltProto

// FUNCTION: 0x00933EA0 GFxMovieRoot::GetCachedLog

// FUNCTION: 0x00933F10 GFxMovieRoot::DragState::DragState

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

// FUNCTION: 0x00934020 GFxLogBase<GFxActionLogger>::`scalar deleting destructor'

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

// FUNCTION: 0x009341E0 GASKeyAsObject::KeyListener::Update

// FUNCTION: 0x00934200
bool GASKeyAsObject::IsKeyDown(int codeArg)
{
    GPtr<GFxKeyboardState> keyboardVar = Keyboard;
    if (keyboardVar)
    {
        return keyboardVar->IsKeyDown(codeArg);
    }
    return false;
}

class StringTokenizer
{
    const char *Str;
    const char *const EndStr;
    const char *Delimiters;
    GASString Token;

    bool IsDelimiter(int chArg) const
    {
        return strchr(Delimiters, chArg) != 0;
    }

    const char *SkipDelimiters()
    {
        while (Str < EndStr)
        {
            if (!IsDelimiter(*Str))
                break;
            Str++;
        }
        return Str;
    }

  public:
    StringTokenizer(GASStringContext *scArg, const char *strArg, const char *delimArg)
        : Str(strArg), EndStr(strArg + strlen(strArg)), Delimiters(delimArg),
          Token(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    StringTokenizer(GASStringContext *scArg, const char *strArg, size_t strSizeArg, const char *delimArg)
        : Str(strArg), EndStr(strArg + strSizeArg), Delimiters(delimArg), Token(scArg->GetBuiltin(GASBuiltin_empty_))
    {
    }
    const char *SetDelimiters(const char *delimArg)
    {
        Delimiters = delimArg;
        return delimArg;
    }
    bool NextToken(char *sepArg)
    {
        if (Str >= EndStr)
            return false;
        const char *pTokenVar;

        pTokenVar = Str;

        while (Str < EndStr)
        {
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

    const GASString &GetToken() const
    {
        return Token;
    }

    StringTokenizer &operator=(const StringTokenizer &)
    {
        return *this;
    }
};

// FUNCTION: 0x00934280
bool GASKeyAsObject::IsKeyToggled(int codeArg)
{
    GPtr<GFxKeyboardState> keyboardVar = Keyboard;
    if (keyboardVar)
    {
        return keyboardVar->IsKeyToggled(codeArg);
    }
    return false;
}

// FUNCTION: 0x00934320
void GASKeyAsObject::KeyIsDown(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyIsDown needs one Argument (the key code)\n");
        return;
    }

    int codeVar = fnArg.Arg(0).ToInt32(fnArg.Env);

    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetBool(koVar->IsKeyDown(codeVar));
}

// FUNCTION: 0x00934380
void GASKeyAsObject::KeyIsToggled(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyIsToggled needs one Argument (the key code)\n");
        return;
    }

    int codeVar = fnArg.Arg(0).ToInt32(fnArg.Env);

    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    fnArg.Result->SetBool(koVar->IsKeyToggled(codeVar));
}

// FUNCTION: 0x00932020 GASObjectInterface::MemberVisitor::`scalar deleting destructor'
// FUNCTION: 0x009343E0
void GAS_GlobalASSetPropFlags(const GASFnCall &fnArg)
{
    UInt versionVar = fnArg.Env->GetVersion();

    GASSERT(fnArg.NArgs == 3 || fnArg.NArgs == 4);
    GASSERT((versionVar == 5) ? (fnArg.NArgs == 3) : true);

    GASObjectInterface *const obj = fnArg.Arg(0).ToObjectInterface(fnArg.Env);
    if (!obj)
        return;

    const GASValue &arg1Var = fnArg.Arg(1);
    GPtr<GASArrayObject> ropsVar;

    if (arg1Var.IsString())
    {

        ropsVar = GASStringProto::StringSplit(fnArg.Env, arg1Var.ToString(fnArg.Env), ",");
    }
    else if (arg1Var.IsObject())
    {
        GASObject *_propsVar = fnArg.Arg(1).ToObject(fnArg.Env);
        if (_propsVar == NULL)
        {
            GASSERT(fnArg.Arg(1).GetType() == GASValue::NULLTYPE);
        }
        else if (_propsVar->GetObjectType() == GASObject::Object_Array)
            ropsVar = static_cast<GASArrayObject *>(_propsVar);
        else if (_propsVar->GetObjectType() == GASObject::Object_String)
            ropsVar = GASStringProto::StringSplit(fnArg.Env, arg1Var.ToString(fnArg.Env), ",");
        else
            return;
    }
    else if (!arg1Var.IsNull())
        return;

    UByte setTrueVar = (UByte)(fnArg.Arg(2).ToInt32(fnArg.Env) & GASPropFlags::PropFlag_Mask);

    UByte setFalseVar = (UByte)((fnArg.NArgs == 3 ? (versionVar == 5 ? ~0 : 0) : fnArg.Arg(3).ToUInt32(fnArg.Env)) &
                                GASPropFlags::PropFlag_Mask);

    GASStringContext *scVar = fnArg.Env->GetSC();

    if (!ropsVar)
    {

        struct MemberVisitor : GASObjectInterface::MemberVisitor
        {
            GASObjectInterface *obj;
            GASStringContext *pSC;
            UByte SetTrue, SetFalse;

            // FUNCTION: 0x00931FF0
            MemberVisitor(GASStringContext *scArg, GASObjectInterface *_objArg, UByte setTrueArg, UByte setFalseArg)
                : obj(_objArg), pSC(scArg), SetTrue(setTrueArg), SetFalse(setFalseArg)
            {
            }

            // FUNCTION: 0x00930980
            virtual void Visit(const GASString &nameArg, const GASValue &, UByte flagsArg)
            {
                GASPropFlags flVar(flagsArg);
                flVar.SetFlags(SetTrue, SetFalse);
                obj->SetMemberFlags(pSC, nameArg, flVar.Flags);
            }
        } visitorVar(scVar, obj, setTrueVar, setFalseVar);

        obj->VisitMembers(scVar, &visitorVar, GASObject::VisitMember_DontEnum);
    }
    else
    {
        for (int iVar = 0, nVar = ropsVar->GetSize(); iVar < nVar; ++iVar)
        {
            const GASValue *elemVar = ropsVar->GetElementPtr(iVar);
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

void GASEnvironment::ForceReleaseLocalFrames()
{
    for (UPInt frameIdx = 0; frameIdx < LocalFrames.size(); ++frameIdx)
    {
        if (LocalFrames[frameIdx])
            LocalFrames[frameIdx]->ReleaseFramesForLocalFuncs();
    }
}

void GASEnvironment::Reset()
{
    ForceReleaseLocalFrames();

    Stack.Reset();
    UInt iVar;
    for (iVar = 0; iVar < sizeof(GlobalRegister) / sizeof(GlobalRegister[0]); ++iVar)
    {
        GlobalRegister[iVar].SetUndefined();
    }
    LocalRegister.resize(0);
    IsInvalidTarget = false;

    CallStack.Reset();
    RecursionGuards.resize(0);
    LocalFrames.resize(0);
}

// FUNCTION: 0x009346C0
GASObject *GASGlobalContext::AddPackage(GASStringContext *scArg, GASObject *parentArg, GASObject *objProtoArg,
                                        const char *const ackageNameArg)
{
    char bufVar[256];
    size_t nameSzVar = strlen(ackageNameArg) + 1;
    const char *nameVar = ackageNameArg;
    GPtr<GASObject> arentVar = parentArg;

    while (nameVar)
    {
        const char *pVar = strchr(nameVar, '.');
        size_t szVar;
        if (pVar)
            szVar = pVar++ - nameVar + 1;
        else
            szVar = nameSzVar - (nameVar - ackageNameArg);

        GASSERT(szVar <= sizeof(bufVar));
        if (szVar > sizeof(bufVar))
            szVar = sizeof(bufVar);

        memcpy(bufVar, nameVar, szVar - 1);
        bufVar[szVar - 1] = '\0';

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

// FUNCTION: 0x009348F0
GASValue *GASEnvironment::LocalRegisterPtr(UInt regArg)

{

    if (regArg >= LocalRegister.size())
    {
        LogError("Invalid local register %d, stack only has %d entries\n", regArg, (int)LocalRegister.size());

        return &GlobalRegister[0];
    }

    return &LocalRegister[LocalRegister.size() - regArg - 1];
}

// FUNCTION: 0x00934930
GFxASCharacter *GASEnvironment::FindTarget(const GASString &athArg, UInt excludeFlagsArg) const
{
    if (athArg.IsEmpty())
        return IsInvalidTarget ? NULL : Target;
    GASSERT(athArg.GetSize() > 0);

    GFxASCharacter *envVar = Target;
    GASSERT(envVar);

    const char *pVar = athArg.ToCStr();
    GASString subpartVar(GetBuiltin(GASBuiltin_empty_));

    if (*pVar == '/')
    {

        envVar = envVar->GetASRootMovie();
        pVar++;
    }
    bool first_callVar = true;
    for (;;)
    {
        const char *nextSlashVar = GAS_NextSlashOrDot(pVar);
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

// FUNCTION: 0x00934A90 std::garray_cc<GASString>::resize_impl

// FUNCTION: 0x00934B50 std::garray<GASUnknown_00934B50>::resize_impl
template void GTL::garray<GASUnknown_00934B50>::resize_impl(UPInt);

// From src/ThirdParty_Scaleform/0x00934BF0_FUN_00934BF0.cpp
// FUNCTION: 0x00934BF0 std::garray<GASWithStackEntry>::resize_impl
template void GTL::garray<GASWithStackEntry>::resize_impl(UPInt);

// FUNCTION: 0x00934CD0 std::garray_cc<GASAsFunctionObject::ArgSpec>::resize_impl

void GASEnvironment::LogScriptMessage(const char *fmtArg, ...) const
{
    va_list argListVar;
    va_start(argListVar, fmtArg);
    if (pASLogger)
        pASLogger->LogScriptMessageVarg(Log_ScriptMessage, fmtArg, argListVar);
    else
        GetLog()->LogMessageVarg(Log_ScriptMessage, fmtArg, argListVar);
    va_end(argListVar);
}

// From src/ThirdParty_Scaleform/0x00934DA0_GArrayDataBase_Resize.cpp
// FUNCTION: 0x00934DA0 std::garray<int>::resize_impl
template void GTL::garray<int>::resize_impl(UPInt);

// FUNCTION: 0x00934E10 std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf>::clear

// FUNCTION: 0x00934E40 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::remove_alt<GASString::NoCaseKey>

bool GASEnvironment::GetVariableRaw(const GASString &varnameArg, GASValue *resultArg,
                                    const GTL::garray<GASWithStackEntry> *withStackArg, GASValue *ownerArg,
                                    UInt excludeFlagsArg) const
{

    GASSERT(strchr(varnameArg.ToCStr(), ':') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '/') == NULL);
    GASSERT(strchr(varnameArg.ToCStr(), '.') == NULL);

    if (!resultArg)
        return false;

    if (ownerArg)
        *ownerArg = 0;

    if (withStackArg)
    {
        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();

            if (objVar == NULL)
            {

                return false;
            }

            if (objVar && objVar->GetMember(const_cast<GASEnvironment *>(this), varnameArg, resultArg))
            {

                if (ownerArg)
                {

                    if (objVar->IsASCharacter())
                        ownerArg->SetAsCharacter((GFxASCharacter *)objVar);
                    else
                        ownerArg->SetAsObject((GASObject *)objVar);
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
                GASLocalFrame *pLocFrVar = GetTopLocalFrame(0);
                if (pLocFrVar && pLocFrVar->SuperThis)
                {
                    GASObjectInterface *const iobjVar = pLocFrVar->SuperThis;
                    GPtr<GASObject> superObjVar;
                    GPtr<GASObject> rotoVar = iobjVar->Get__proto__();

                    if (rotoVar)
                    {

                        GASValue thisValVar;
                        GetVariable(GetBuiltin(GASBuiltin_this), &thisValVar, withStackArg);

                        GASFunctionRef __ctor__Var = rotoVar->Get__constructor__(GetSC());

                        superObjVar = *new GASSuperObject(rotoVar->Get__proto__(), thisValVar.ToObjectInterface(this),
                                                          __ctor__Var);

                        resultArg->SetAsObject(superObjVar);

                        const_cast<GASEnvironment *>(this)->SetLocal(GetBuiltin(GASBuiltin_super), *resultArg);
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

    GASObject *globalVar = GetGC()->pGlobal;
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

            const char *tailVar = 0;
            SInt levelVar = GFxMovieRoot::ParseLevelName(varnameArg.ToCStr(), &tailVar, IsCaseSensitive());
            if ((levelVar != -1) && !*tailVar)
            {
                GFxASCharacter *lmVar = Target->GetLevelMovie(levelVar);
                resultArg->SetAsCharacter(lmVar);
                return lmVar ? true : false;
            }
        }
    }

    if (globalVar && globalVar->GetMember(const_cast<GASEnvironment *>(this), varnameArg, resultArg))
    {
        if (ownerArg)
            *ownerArg = globalVar;
        return true;
    }

    if (!(excludeFlagsArg & NoLogOutput))
        LogAction("GetVariableRaw(\"%s\") failed, returning UNDEFINED.\n", varnameArg.ToCStr());
    return false;
}

// FUNCTION: 0x00935070 std::ghash_set<GASValue>::find_index_core<GASString>

// FUNCTION: 0x009350E0 std::ghash_set::find_index_core

// FUNCTION: 0x00935150 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::find_index_core<GASString::NoCaseKey>

// FUNCTION: 0x009351F0 GAS_Invoke0

const GASValue *GASEnvironment::FindLocal(const GASString &varnameArg) const
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar)
            return 0;
        do
        {
            const GASValue *trVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive());
            if (trVar)
                return trVar;
            int version = (int)GetVersion();
            if (version >= 5 &&
                GetBuiltin(GASBuiltin_arguments).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            if (version >= 6 && GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return 0;
}

// FUNCTION: 0x00935230 GFxMovieRoot::SetDragState

bool GASEnvironment::FindLocal(const GASString &varnameArg, GASValue *valueArg) const
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar)
            return false;
        do
        {
            GASValue *resultVar;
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

// FUNCTION: 0x009352B0 GAS_GlobalTrace

bool GASEnvironment::IsPath(const GASString &varPathArg)
{

    GASSERT(varPathArg.IsNotPath() == false);
    if (varPathArg.GetHashFlags() & GASString::Flag_PathCheck)
        return 1;

    const char *strVar = varPathArg.ToCStr();
    if (strchr(strVar, ':') != NULL || strchr(strVar, '/') != NULL || strchr(strVar, '.') != NULL)
    {

        varPathArg.SetPathFlags(GASString::Flag_PathCheck | 0);
        return 1;
    }
    else
    {
        varPathArg.SetPathFlags(GASString::Flag_PathCheck | GASString::Flag_IsNotPath);
        return 0;
    }
}

// FUNCTION: 0x00935490
bool GASActionBuffer::ResolveFrameNumber(GASEnvironment *env, const GASValue &frameValue, GFxASCharacter **pptarget,
                                         UInt *pframeNumber)
{
    GFxASCharacter *ptarget = env->GetTarget();
    bool success = false;
    if (frameValue.GetType() == GASValue::STRING)
    {
        GASString str(frameValue.ToString(env));
        int len = (int)str.GetLength();
        for (int i = 0; i < len; ++i)
        {
            if (str.GetCharAt(i) == ':')
            {
                GASString targetStr(str.Substring(0, i));
                ptarget = env->FindTarget(targetStr);
                if (ptarget)
                {
                    if (i < len)
                    {
                        str = str.Substring(i + 1, len + 1);
                        break;
                    }
                    ptarget = 0;
                }
            }
        }
        if (ptarget)
        {
            if (ptarget->GetLabeledFrame(str.ToCStr(), pframeNumber, true))
                success = true;
        }
    }
    else if (frameValue.IsObject())
    {
    }
    else if (frameValue.IsNumber())
    {
        *pframeNumber = (UInt)(frameValue.ToNumber(env) - 1.0);
        success = true;
    }
    if (success && pptarget)
        *pptarget = ptarget;
    return success;
}

// FUNCTION: 0x00935650
GFxASCharacter *GASEnvironment::FindTargetByValue(const GASValue &value)
{
    if (value.GetType() == GASValue::CHARACTER)
        return value.ToASCharacter(this);
    if (value.GetType() == GASValue::STRING)
        return FindTarget(value.ToString(this));
    LogScriptError("Error: Invalid movie clip path; neither string nor object\n");
    return 0;
}

// FUNCTION: 0x009356C0 std::garray_base<GASWithStackEntry,std::garray<GASWithStackEntry> >::operator=

// FUNCTION: 0x00935740 std::garray_base<GWeakPtr<GRefCountBaseImpl>,std::garray<GWeakPtr<GRefCountBaseImpl> > >::operator=

// FUNCTION: 0x009357B0 std::ghash_set<GASFunctionRef>::clear

// FUNCTION: 0x00935810 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::remove_alt<GASString>

inline GPtr<GASObject> GASEnvironment::OperatorNew(const GASString &classNameArg, int nargsArg, int argsTopOffArg)
{
    GASSERT(classNameArg != "");

    GASObject *globalVar = GetGC()->pGlobal;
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

// FUNCTION: 0x009358D0 std::ghash_set<RecursionDescr>::find_index_core

// FUNCTION: 0x00935940 std::ghash_set<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_hashf,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_althashf,std::ghashset_entry<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_hashf> >::set_raw_capacity

void GASLocalFrame::ReleaseFramesForLocalFuncs()
{
    for (GASStringHash<GASValue>::iterator iterVar = Variables.begin(); iterVar != Variables.end(); ++iterVar)
    {

        GASValue &valueVar = iterVar->second;
        if (valueVar.IsFunction())
        {

            if (LocallyDeclaredFuncs.get(valueVar.V.FunctionValue.GetObjectPtr()) != 0)
                valueVar.V.FunctionValue.SetInternal(true);
        }
    }
    SuperThis = 0;
}

// FUNCTION: 0x00935A90 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00935BE0 std::ghash_set<RecursionDescr>::find_index_core<void const *>

// From src/ThirdParty_Scaleform/0x00935C50_FUN_00935C50.cpp
// FUNCTION: 0x00935C50 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GASLazyClassFactory>::container::find_index_core<GASString>(const GASString &,
                                                                                             size_t) const;

// FUNCTION: 0x00935CC0
const GASAsFunctionObject::ArgSpec &GASAsFunctionObject::AddArg(int reg, const GASString &name)
{
    Args.resize(Args.size() + 1);
    ArgSpec &arg = Args.back();
    arg.Register = reg;
    arg.Name = name;
    return arg;
}

// FUNCTION: 0x00935D10
GASString GASGlobalContext::FindClassName(GASEnvironment *penv, GASObjectInterface *iobjArg)
{
    if (iobjArg)
    {
        GASObject *objVar;
        if (iobjArg->IsASCharacter())
            objVar = static_cast<GFxASCharacter *>(iobjArg)->GetASObject();
        else
            objVar = static_cast<GASObject *>(iobjArg);

        GASObject::MemberHash::const_iterator itVar = pGlobal->Members.begin();

        for (; itVar != pGlobal->Members.end(); ++itVar)
        {
            const GASString &nmVar = itVar->first;
            const GASMember &mVar = itVar->second;
            const GASValue &valVar = mVar.Value;
            if (objVar->IsFunction())
            {
                if (valVar.IsFunction() && valVar.ToFunction(penv).GetObjectPtr() == objVar)
                    return nmVar;
            }
            else
            {
                if (valVar.IsObject() && valVar.ToObject(penv) == objVar)
                    return nmVar;
                if (valVar.IsFunction())
                {
                    GASFunctionRef fVar = valVar.ToFunction(penv);
                    GASValue rotoValVar;
                    if (fVar->GetMemberRaw(penv->GetSC(), GetBuiltin(GASBuiltin_prototype), &rotoValVar))
                    {
                        if (rotoValVar.IsObject() && rotoValVar.ToObject(penv) == objVar)
                            return nmVar + ".prototype";
                    }
                }
            }
        }
    }
    return GetBuiltin(GASBuiltin_unknown_);
}

// Reads the constant pool (ActionConstantPool) at startPc into Dictionary, once per buffer.
// From src/ThirdParty_Scaleform/0x00935F40_FUN_00935F40.cpp
// FUNCTION: 0x00935F40
void GASActionBuffer::ProcessDeclDict(GASStringContext *psc, UInt startPc, UInt stopPc, GFxActionLogger &logger)
{
    const UByte *buffer = GetBufferPtr();
    if (DeclDictProcessedAt == (int)startPc)
        return;
    if (DeclDictProcessedAt != -1)
    {
        if (logger.IsVerboseActionErrors())
            logger.LogScriptError("Error: ProcessDeclDict(%d, %d) - DeclDict was already processed at %d\n", startPc,
                                  stopPc, DeclDictProcessedAt);
        return;
    }
    DeclDictProcessedAt = startPc;
    UInt count = buffer[startPc + 3] | (buffer[startPc + 4] << 8);
    UInt i = startPc + 2;
    Dictionary.resize(count);
    for (UInt ct = 0; ct < count; ct++)
    {
        Dictionary[ct] = psc->CreateString((const char *)&buffer[i + 3]);
        while (buffer[i + 3])
        {
            if (i >= stopPc)
            {
                if (logger.IsVerboseActionErrors())
                    logger.LogScriptError("Error: Action buffer dict length exceeded\n");
                for (; ct < count; ct++)
                    Dictionary[ct] = psc->CreateString("<invalid>");
                return;
            }
            i++;
        }
        i++;
    }
}

// FUNCTION: 0x00936110
void GASEnvironment::UnwindTryBlocks(UInt pc, int *ptryBlocksCount)
{
    int n = *ptryBlocksCount;
    if (n > 0)
    {
        for (; unkB4.size() > 0 && n >= 0; --n)
        {
            const GASUnknown_00934B50 &tb = unkB4[unkB4.size() - 1];
            if (pc >= (UInt)tb.StartPc &&
                pc < tb.StartPc + (UInt)(UInt16)(tb.pActionData[1] | (tb.pActionData[2] << 8)))
                return;
            --(*ptryBlocksCount);
            unkB4.resize(unkB4.size() - 1);
        }
    }
}

// FUNCTION: 0x00936190
GASUnknown_00934B50 GASEnvironment::PopTryBlock()
{
    const UPInt size = unkB4.size();
    GASUnknown_00934B50 block = unkB4[size - 1];
    unkB4.resize(size - 1);
    return block;
}

// FUNCTION: 0x009361D0 std::garray_base<GASWithStackEntry,std::garray<GASWithStackEntry> >::push_back

// FUNCTION: 0x00936220 GASPagedStack<GPtr<GASFunctionObject> >::PopPage

// From src/ThirdParty_Scaleform/0x009362A0_FUN_009362A0.cpp
// FUNCTION: 0x009362A0 std::garray_base<unsigned int,std::garray<unsigned int> >::garray_base
template GTL::garray_base<unsigned int, GTL::garray<unsigned int> >::garray_base(
    const GTL::garray_base<unsigned int, GTL::garray<unsigned int> > &);

// FUNCTION: 0x00936340 std::ghash_set<GASFunctionRef>::set_raw_capacity

// GASEnvironment::RecursionGuardHash's container::remove_alt<const void *>. Written on the real template
// (`template void GASEnvironment::RecursionGuardHash::container::remove_alt<const void *>(const void *const &);`)
// it compiles to the same bytes, but its entry copy (ghashset_entry's copy constructor) is folded into
// 0x00933D70, which the address library names only Math::Vector4f's copy constructor; the local form below
// keeps that name until the library records the fold.

// FUNCTION: 0x009364A0 std::ghash_set::remove_alt

// FUNCTION: 0x00936560 std::ghash_set::find_index_core

// FUNCTION: 0x00936610 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::check_expand

// FUNCTION: 0x00936650 std::ghash_set<GASValue>::set_raw_capacity

// FUNCTION: 0x009367C0 std::ghash_set<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_hashf,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_althashf,std::ghashset_entry<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_hashf> >::add<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> > >

// FUNCTION: 0x00936910 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::add<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> > >

// FUNCTION: 0x00936A50
void GASActionBufferData::Read(GFxStream *inArg)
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
        GUNUSED2(instructionStartVar, pcVar);
#endif

        if (actionIdVar == 0)
        {

            break;
        }
    }

    GASSERT(Buffer[Buffer.size() - 1] == 0);
}

// From src/ThirdParty_Scaleform/0x00936C90_FUN_00936C90.cpp
// FUNCTION: 0x00936C90
void GASEnvironment::PushTryBlock(const GASUnknown_00934B50 &block)
{
    unkB4.push_back(block);
}

// FUNCTION: 0x00936CD0 GASPagedStack<GASValue>::Pop

// FUNCTION: 0x00936D10 std::garray<GASWithStackEntry>::~garray<GASWithStackEntry>

// FUNCTION: 0x00936D30 std::garray_base<GWeakPtr<GRefCountBaseImpl> >::remove

// FUNCTION: 0x00936D90 GASPagedStack::Pop

// FUNCTION: 0x00936DD0 std::garray<std::ghash_uncached<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> > >::resize_impl

// FUNCTION: 0x00936EC0 GASEnvironment::Push<int>
template void GASEnvironment::Push<int>(const int &);

// FUNCTION: 0x00936EF0 GASEnvironment::Push<enum GASValue::type>
template void GASEnvironment::Push<GASValue::type>(const GASValue::type &);

// FUNCTION: 0x00936F20 GASEnvironment::Push<bool>

// FUNCTION: 0x00936F50 GASEnvironment::Push<double>

// FUNCTION: 0x00936F80 GASEnvironment::Push<GASString>

// FUNCTION: 0x00936FC0 GASEnvironment::Push<GASObject *>

// FUNCTION: 0x00936FF0 GASEnvironment::Push<float>

// FUNCTION: 0x00937030 std::ghash_set<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_hashf,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_althashf,std::ghashset_entry<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >,std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_hashf> >::add<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_ref>

// FUNCTION: 0x00937190 std::ghash_set<RecursionDescr>::add<node_ref>

// FUNCTION: 0x009372E0 std::ghash_set::add

// FUNCTION: 0x009374A0 std::ghash_set<std::ghash_node<GASString,GASValue,GASStringHashFunctor>,std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASValue,GASStringHashFunctor>,std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GASValue,GASStringHashFunctor> >

// FUNCTION: 0x00937660 GASActionBuffer::GASActionBuffer

bool GAS_InvokeParsed(const char *methodName, GASValue *result, GASObjectInterface *pthis, GASEnvironment *penv,
                      const char *methodArgFmt, va_list args);

// Parses invocation arguments, reverses them on the stack, invokes the target,
// and pops them.
// From src/ThirdParty_Scaleform/0x009376C0_FUN_009376C0.cpp
// FUNCTION: 0x009376C0
bool GAS_InvokeParsed(const GASValue &method, GASValue *presult, GASObjectInterface *pthisPtr, GASEnvironment *penv,
                      const char *pmethodArgFmt, va_list args, const char *pmethodName)
{
    UInt nargs = 0;
    double number;

    if (pmethodArgFmt)
    {
        const int base = penv->GetTopIndex();
        const char *p = pmethodArgFmt;
        for (char c = *p++; c != 0; c = *p++)
        {
            if (c == '%')
            {
                c = *p++;
                if (c == 'd')
                {
                    penv->Push(va_arg(args, int));
                }
                else if (c == 'u')
                {
                    penv->Push(GASValue());
                }
                else if (c == 'n')
                {
                    penv->Push(GASValue::NULLTYPE);
                }
                else if (c == 'b')
                {
                    penv->Push(va_arg(args, int) != 0);
                }
                else if (c == 'f')
                {
                    number = va_arg(args, double);
                    penv->Push(number);
                }
                else if (c == 'h')
                {
                    c = *p++;
                    if (c == 'f')
                    {
                        number = va_arg(args, double);
                        penv->Push(number);
                    }
                    else
                    {
                        penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%h%c'\n", pmethodName,
                                             pmethodArgFmt, c);
                    }
                }
                else if (c == 's')
                {
                    penv->Push(penv->CreateString(va_arg(args, const char *)));
                }
                else if (c == 'l')
                {
                    c = *p++;
                    if (c == 's')
                    {
                        penv->Push(penv->CreateString(va_arg(args, const wchar_t *)));
                    }
                    else
                    {
                        penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%l%c'\n", pmethodName,
                                             pmethodArgFmt, c);
                    }
                }
                else
                {
                    penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid format '%%%c'\n", pmethodName,
                                         pmethodArgFmt, c);
                }
            }
            else
            {
                penv->LogScriptError("Error: InvokeParsed('%s','%s') - invalid char '%c'\n", pmethodName, pmethodArgFmt,
                                     c);
            }
            while (*p && (*p == ' ' || *p == '\t' || *p == ','))
                ++p;
        }

        nargs = (UInt)(penv->GetTopIndex() - base);
        int half = (int)nargs >> 1;
        UInt low = 0, high = nargs;
        for (int i = 0; i < half; ++i, ++low, --high)
        {
            GTL::gswap(penv->Bottom(base + low + 1), penv->Bottom(base + high));
        }
    }

    int top = penv->GetTopIndex();
    bool invoked = GAS_Invoke(method, presult, pthisPtr, penv, nargs, top, pmethodName);
    penv->Drop(nargs);
    return invoked;
}

// FUNCTION: 0x00937A90
void GASKeyAsObject::CleanupListeners()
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

// FUNCTION: 0x00937BC0
void GASKeyAsObject::AddListener(GRefCountBaseImpl *ref, GASObjectInterface *listener)
{
    CleanupListeners();
    for (UPInt i = 0, count = Listeners.size(); i < count; ++i)
    {
        if (Listeners[i] == listener)
            return;
    }
    Listeners.push_back(listener);
    ListenerWeakRefs.push_back(ref);
}

// FUNCTION: 0x00937C70
void GASKeyAsObject::RemoveListener(GRefCountBaseImpl *refArg, GASObjectInterface *listenerArg)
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

// FUNCTION: 0x00937D70
void GASKeyAsObject::KeyAddListener(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyAddListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject *listenerObjVar = fnArg.Arg(0).IsObject() ? fnArg.Arg(0).ToObject(fnArg.Env) : 0;
    GFxASCharacter *listenerCharVar = fnArg.Arg(0).ToASCharacter(fnArg.Env);
    GASObjectInterface *listenerVar;
    GRefCountBaseImpl *listenerRefVar;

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

    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    koVar->AddListener(listenerRefVar, listenerVar);
}

// FUNCTION: 0x00937E20
void GASKeyAsObject::KeyRemoveListener(const GASFnCall &fnArg)
{
    if (fnArg.NArgs < 1)
    {
        fnArg.Env->LogScriptError("Error: KeyRemoveListener needs one Argument (the listener object)\n");
        return;
    }

    GASObject *listenerObjVar = fnArg.Arg(0).IsObject() ? fnArg.Arg(0).ToObject(fnArg.Env) : 0;
    GFxASCharacter *listenerCharVar = fnArg.Arg(0).ToASCharacter(fnArg.Env);
    GASObjectInterface *listenerVar;
    GRefCountBaseImpl *listenerRefVar;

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

    GASKeyAsObject *koVar = (GASKeyAsObject *)fnArg.ThisPtr;
    GASSERT(koVar);

    koVar->RemoveListener(listenerRefVar, listenerVar);
}

// FUNCTION: 0x00937ED0 GASDoAction::Read

// FUNCTION: 0x00937F50 GASDoAction::Execute

// FUNCTION: 0x00937FD0 GASDoAction::ExecuteWithPriority

// FUNCTION: 0x00938050 GASDoInitAction::Execute

// FUNCTION: 0x009380D0
void GSTDCALL GFx_DoActionLoader(GFxLoadProcess *pArg, const GFxTagInfo &tagInfoArg)
{
    pArg->LogParse("tag %d: DoActionLoader\n", tagInfoArg.TagType);
    pArg->LogParseAction("-- actions in frame %d\n", pArg->GetLoadingFrame());

    GASSERT(pArg);
    GASSERT(tagInfoArg.TagType == GFxTag_DoAction);

    GASDoAction *daVar = pArg->AllocTag<GASDoAction>();
    daVar->Read(pArg->GetStream());
    pArg->AddExecuteTag(daVar);
}

// FUNCTION: 0x00938180
void GSTDCALL GFx_DoInitActionLoader(GFxLoadProcess *pArg, const GFxTagInfo &tagInfoArg)
{
    GASSERT(tagInfoArg.TagType == GFxTag_DoInitAction);

    int spriteCharacterIdVar = pArg->ReadU16();

    pArg->LogParse("  tag %d: DoInitActionLoader\n", tagInfoArg.TagType);
    pArg->LogParseAction("  -- init actions for sprite %d\n", spriteCharacterIdVar);

    GASDoAction *daVar = pArg->AllocTag<GASDoInitAction>();
    daVar->Read(pArg->GetStream());
    pArg->AddInitAction(GFxResourceId(spriteCharacterIdVar), daVar);
}

// FUNCTION: 0x009382C0
bool GASEnvironment::GetMember(GASObjectInterface *pobj, const GASString &name, GASValue *pval)
{
    bool rv = pobj->GetMember(this, name, pval);
    if (rv && pval->IsProperty())
    {
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->GetPropertyValue(this, pch ? pch.GetPtr() : pobj, pval);
    }
    else if (pval->IsResolveHandler())
    {
        GASFunctionRef resolveHandler = pval->ToResolveHandler();
        Push(name);
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->SetUndefined();
        resolveHandler.Invoke(GASFnCall(pval, pch ? pch.GetPtr() : pobj, this, 1, GetTopIndex()));
        Drop1();
        rv = true;
    }
    return rv;
}

// FUNCTION: 0x00938450
bool GASEnvironment::GetMember(GASObjectInterface *pobj, const GASValue &name, GASValue *pval)
{
    bool rv = pobj->GetMember(this, name, pval);
    if (rv && pval->IsProperty())
    {
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->GetPropertyValue(this, pch ? pch.GetPtr() : pobj, pval);
    }
    else if (pval->IsResolveHandler())
    {
        GASFunctionRef resolveHandler = pval->ToResolveHandler();
        Push(name);
        GPtr<GFxASCharacter> pch = pobj->ToASCharacter();
        pval->SetUndefined();
        resolveHandler.Invoke(GASFnCall(pval, pch ? pch.GetPtr() : pobj, this, 1, GetTopIndex()));
        Drop1();
        rv = true;
    }
    return rv;
}

// FUNCTION: 0x009385D0 GASPagedStack::Pop2

// FUNCTION: 0x00938630 GASPagedStack<GASValue>::Pop3

// FUNCTION: 0x009386A0 GASStringHash<GASFunctionRef>::get_CaseInsensitive

// FUNCTION: 0x00938700 GASStringHash<GASValue>::find_CaseInsensitive

// FUNCTION: 0x00938760 GASStringHash<GASFunctionRef>::find_CaseInsensitive

// FUNCTION: 0x009387C0 std::ghash_set<>::set<std::ghash_node<GASFunctionObject *,int,std::gfixed_size_hash<GASFunctionObject *> >::node_ref>

// FUNCTION: 0x00938840 std::ghash_set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_althashf,std::ghashset_entry<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >,std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_hashf> >::set<std::ghash_node<void const *,GASEnvironment::RecursionDescr,std::gidentity_hash<void const *> >::node_ref>

// FUNCTION: 0x009388A0 std::ghash_set<std::ghash_node<GASString,GASValue,GASStringHashFunctor>,std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASValue,GASStringHashFunctor>,std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GASValue,GASStringHashFunctor>::node_ref>

// FUNCTION: 0x00938AC0
void GASKeyAsObject::NotifyListeners(GASStringContext *scArg, int codeArg, UByte asciiArg, UInt32 wcharCodeArg,
                                     int eventIdArg)
{
    LastKeyCode = codeArg;
    LastAsciiCode = asciiArg;
    LastWcharCode = wcharCodeArg;

    if (Listeners.size() > 0)
    {
        GTL::garray<GWeakPtr<GRefCountBaseImpl> > listenerWeakRefsVar = ListenerWeakRefs;
        GTL::garray<GASObjectInterface *> listenersVar = Listeners;

        UPInt iVar;
        UPInt nVar = listenersVar.size();
        for (iVar = 0; iVar < nVar; iVar++)
        {
            GPtr<GRefCountBaseImpl> listernerRefVar = listenerWeakRefsVar[iVar];

            if (listernerRefVar)
            {
                GASValue methodVar;
                GASObjectInterface *listenerVar = listenersVar[iVar];
                GASStringContext *sctempVar = scArg;
                if (listenerVar->IsASCharacter())
                    sctempVar = listenerVar->ToASCharacter()->GetASEnvironment()->GetSC();

                if (listenerVar && listenerVar->GetMemberRaw(
                                       sctempVar, GFxEventId(UByte(eventIdArg)).GetFunctionName(sctempVar), &methodVar))
                {
                    GAS_Invoke(methodVar, NULL, listenerVar, NULL, 0, 0, NULL);
                }
            }
        }
    }
}

// FUNCTION: 0x00938CB0
void GASEnvironment::RecursionGuardEnd(RecursionType typeArg, const void *trArg)
{
    GASSERT(int(typeArg) < int(RecursionGuards.size()));
    RecursionDescr *pVar;
    if ((pVar = RecursionGuards[typeArg].get(trArg)) != NULL)
    {
        GASSERT(pVar->CurLevel);
        if (--pVar->CurLevel == 0)
            RecursionGuards[typeArg].remove(trArg);
    }
    else
        GASSERT(0);
}

// From src/ThirdParty_Scaleform/0x00938D10_FUN_00938D10.cpp
// FUNCTION: 0x00938D10
void __fastcall FUN_00938D10(GASLocalFrame *self)
{
    for (GASStringHash<GASValue>::iterator iterVar = self->Variables.begin(); iterVar != self->Variables.end();
         ++iterVar)
    {
        GASValue &valueVar = iterVar->second;
        if (valueVar.IsFunction())
        {
            if (self->LocallyDeclaredFuncs.get(valueVar.V.FunctionValue.GetObjectPtr()) != 0)
                valueVar.V.FunctionValue.SetInternal(true);
        }
    }
    self->SuperThis = 0;
}

// FUNCTION: 0x00938E40 GASStringHash<GASValue>::find_CaseCheck

// FUNCTION: 0x00938EC0 GASStringHash<GASFunctionRef>::find_CaseCheck

// FUNCTION: 0x00938F40
GASLocalFrame::~GASLocalFrame()
{
}

// FUNCTION: 0x00938FB0 GASKeyAsObject::KeyListener::OnKeyDown

// FUNCTION: 0x00938FE0 GASKeyAsObject::KeyListener::OnKeyUp

// From src/ThirdParty_Scaleform/0x00939010_FUN_00939010.cpp
// FUNCTION: 0x00939010
GASLazyClassFactory *GASGlobalContext::FindLazyClassFactory(GASString name) const
{
    GASStringHash<GASLazyClassFactory> *table =
        reinterpret_cast<GASStringHash<GASLazyClassFactory> *>((char *)this + 0x278);
    GASLazyClassFactory *entry = table->get_CaseCheck(name, true);
    if (entry)
        return entry;
    return 0;
}

// FUNCTION: 0x00939080 GASGlobalContext::UnregisterClassA

// FUNCTION: 0x00939120 GASGlobalContext::FindRegisteredClass

// FUNCTION: 0x00939190 GASGlobalContext::UnregisterAllClasses

// Looks up a lazy class entry in GASGlobalContext (+0x278) by GASString (passed
// by value).
// FUNCTION: 0x009391B0
GASValue *GASEnvironment::FindLocal(const GASString &varnameArg)
{
    if (LocalFrames.size() > 0)
    {
        GPtr<GASLocalFrame> localFrameVar = GetTopLocalFrame();
        if (!localFrameVar)
            return 0;
        do
        {
            GASValue *trVar = localFrameVar->Variables.get_CaseCheck(varnameArg, IsCaseSensitive());
            if (trVar)
                return trVar;
            int version = (int)GetVersion();
            if (version >= 5 &&
                GetBuiltin(GASBuiltin_arguments).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            if (version >= 6 && GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(varnameArg, IsCaseSensitive()))
                break;
            localFrameVar = localFrameVar->PrevFrame;
        } while (localFrameVar);
    }
    return 0;
}

// FUNCTION: 0x00939360
GASLocalFrame *GASEnvironment::CreateNewLocalFrame()
{
    GPtr<GASLocalFrame> frameVar = *new GASLocalFrame;
    LocalFrames.push_back(frameVar);
    return frameVar;
}

// FUNCTION: 0x00939400
bool GASEnvironment::RecursionGuardStart(RecursionType typeArg, const void *trArg, int maxRecursionAllowedArg)
{
    if (int(typeArg) >= int(RecursionGuards.size()))
    {
        RecursionGuards.resize(typeArg + 1);
    }
    RecursionDescr *pVar;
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

// FUNCTION: 0x009394B0 GASStringHash<GASFunctionRef>::set_CaseCheck

// FUNCTION: 0x00939530
GASGlobalContext::~GASGlobalContext()
{
}

// From src/ThirdParty_Scaleform/0x00939590_FUN_00939590.cpp
// FUNCTION: 0x00939590
GASObject *GASGlobalContext::ResolveFunctionName(const GASString &className) const
{
    GASLazyClassFactory *pfactory = FindLazyClassFactory(className);
    if (pfactory)
    {
        if (!pfactory->pOwner)
        {
            GASFunctionRef ctor = pfactory->pCreateFunc(const_cast<GASGlobalContext *>(this));
            pfactory = FindLazyClassFactory(className);
            pfactory->pOwner = ctor.GetObjectPtr();
        }
        return pfactory->pOwner;
    }
    return 0;
}

// FUNCTION: 0x00939640
GPtr<GASObject> GASGlobalContext::GetPrototype(GASBuiltinType type) const
{
    const GPtr<GASObject> *pproto = Prototypes.get(type);
    if (!pproto)
    {
        ResolveFunctionName(GetBuiltin(type));
        pproto = Prototypes.get(type);
    }
    return pproto ? *pproto : GPtr<GASObject>();
}

// FUNCTION: 0x009396F0 GASGlobalContext::RegisterClass

// Same-TU partners from GFxAction.cpp (VC8 c2.dll compiles whole TU bottom-up)
bool GASEnvironment::ParsePath(GASStringContext *scArg, const GASString &varPathArg, GASString *pathArg,
                               GASString *varArg)
{

    int colonIndexVar = -1;
    const char *cstrVar = varPathArg.ToCStr();
    const char *pVar;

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

// FUNCTION: 0x00939720
bool GASEnvironment::IsAvailable(const GASString &varnameArg, const GTL::garray<GASWithStackEntry> *withStackArg) const
{
    if (varnameArg.IsEmpty())
        return false;

    GFxASCharacter *targetVar = Target;
    GASString athVar(GetBuiltin(GASBuiltin_empty_));
    GASString varVar(GetBuiltin(GASBuiltin_empty_));
    GASValue valVar;
    GASStringContext *scVar = GetSC();

    GetVarParams params = {&varnameArg, &valVar, withStackArg, NULL, NULL, NoLogOutput};
    if (GetVariable(&params))
        return true;

    if (ParsePath(scVar, varnameArg, &athVar, &varVar))
    {
        if ((targetVar = FindTarget(athVar, NoLogOutput)) == 0)
            return 0;
        return targetVar->GetMemberRaw(scVar, varVar, &valVar);
    }

    if (withStackArg)
    {
        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();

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
        if (GetBuiltin(GASBuiltin_this) == varnameArg || GetBuiltin(GASBuiltin__root) == varnameArg ||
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
        const char *tailVar = 0;
        SInt levelVar = GFxMovieRoot::ParseLevelName(varnameArg.ToCStr(), &tailVar, IsCaseSensitive());
        if ((levelVar != -1) && !*tailVar)
        {
            if (Target->GetLevelMovie(levelVar))
                return true;
        }
    }

    GASObject *globalVar = GetGC()->pGlobal;
    if (globalVar && globalVar->GetMemberRaw(scVar, varnameArg, &valVar))
        return true;

    return false;
}

// FUNCTION: 0x00939AB0
void GASEnvironment::SetVariableRaw(const GASString &varnameArg, const GASValue &valArg,
                                    const GTL::garray<GASWithStackEntry> *withStackArg)
{
    if (withStackArg)
    {

        for (int iVar = (int)withStackArg->size() - 1; iVar >= 0; iVar--)
        {
            GASObjectInterface *objVar = (*withStackArg)[iVar].GetObjectInterface();
            GASValue dummyVar;
            if (objVar && objVar->GetMember(this, varnameArg, &dummyVar))
            {

                objVar->SetMember(this, varnameArg, valArg);
                return;
            }
        }
    }

    GASValue *valueVar = FindLocal(varnameArg);
    if (valueVar)
    {

        *valueVar = valArg;
        return;
    }

    GASSERT(Target);
    Target->SetMember(this, varnameArg, valArg);
}

static inline bool FindLocalValue(const GASEnvironment *env, const GASString &varname, GASValue *pvalue)
{
    const GASValue *plocal = env->FindLocal(varname);
    if (plocal && pvalue)
    {
        *pvalue = *plocal;
        return true;
    }
    return plocal != 0;
}

// FUNCTION: 0x00939BB0 GASStringHash<GASValue>::set_CaseCheck

// FUNCTION: 0x00939C30
GASSuperObject::GASSuperObject(GASObject *superProtoArg, GASObjectInterface *_thisArg, const GASFunctionRef &ctorArg)
    : SuperProto(superProtoArg), RealThis(_thisArg), Constructor(ctorArg)
{
    pProto = superProtoArg;
}

// FUNCTION: 0x00939CB0 GASSuperObject::Get__constructor__

// FUNCTION: 0x00939CE0 GASSuperObject::SetMember

// FUNCTION: 0x00939CF0 GASSuperObject::SetMemberRaw

// FUNCTION: 0x00939D00 GASSuperObject::GetMember

// FUNCTION: 0x00939D10 GASSuperObject::GetMemberRaw

// FUNCTION: 0x00939D20 GASSuperObject::FindMember

// FUNCTION: 0x00939D30 GASSuperObject::DeleteMember

// FUNCTION: 0x00939D40 GASSuperObject::SetMemberFlags

// FUNCTION: 0x00939D50 GASSuperObject::VisitMembers

// FUNCTION: 0x00939D60 GASSuperObject::HasMember

// FUNCTION: 0x00939D70 GASSuperObject::~GASSuperObject

// A movie clip object made by `new MovieClip()`: no sprite, the MovieClip prototype.
// FUNCTION: 0x00939DF0
GASMovieClipObject::GASMovieClipObject(GASEnvironment *penv) : GASObject()
{
    commonInit();
    GPtr<GASObject> proto = penv->GetGC()->GetPrototype(GASBuiltin_MovieClip);
    Set__proto__(penv->GetSC(), proto);
}

// FUNCTION: 0x00939E70 GASMovieClipObject::~GASMovieClipObject

// FUNCTION: 0x00939ED0
GASObject *GASMovieClipCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASMovieClipObject(penv);
}

// FUNCTION: 0x00939F00
GASKeyAsObject::GASKeyAsObject(GFxKeyboardState *keyboard)
    : LastKeyCode(0), LastAsciiCode(0), LastWcharCode(0), Keyboard(keyboard)
{
    pDelegateKeyListener = *new KeyListener(this);
}

// FUNCTION: 0x00939FD0 GASKeyAsObject::~GASKeyAsObject

// FUNCTION: 0x0093A060
GASObject *GASKeyAsObject::CreateGlobalObject(GASStringContext *scArg, GFxMovieRoot *rootArg)
{

    GPtr<GFxKeyboardState> keyboardVar = rootArg->pKeyboardState;
    GASKeyAsObject *keyObjVar = new GASKeyAsObject(keyboardVar);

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
#undef KEY_CONST

    keyObjVar->SetConstMemberRaw(scArg, "addListener", &GASKeyAsObject::KeyAddListener);
    keyObjVar->SetConstMemberRaw(scArg, "getAscii", &GASKeyAsObject::KeyGetAscii);
    keyObjVar->SetConstMemberRaw(scArg, "getCode", &GASKeyAsObject::KeyGetCode);
    keyObjVar->SetConstMemberRaw(scArg, "isDown", &GASKeyAsObject::KeyIsDown);
    keyObjVar->SetConstMemberRaw(scArg, "isToggled", &GASKeyAsObject::KeyIsToggled);
    keyObjVar->SetConstMemberRaw(scArg, "removeListener", &GASKeyAsObject::KeyRemoveListener);

    keyboardVar->AddListener(keyObjVar->GetDelegateListener());

    return keyObjVar;
}

// FUNCTION: 0x0093A640 GASGlobalObject::GetMember
inline bool GASGlobalObject::GetMember(GASEnvironment *envArg, const GASString &nameArg, GASValue *valArg)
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

// FUNCTION: 0x0093A6A0 GASGlobalObject::SetMember
inline bool GASGlobalObject::SetMember(GASEnvironment *envArg, const GASString &nameArg, const GASValue &valArg,
                                       const GASPropFlags &flagsArg)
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
            GFxMovieRoot *rootVar = envArg->GetMovieRoot();
            if (rootVar)
                rootVar->SetNoInvisibleAdvanceFlag(valArg.ToBool(envArg));
        }
    }
    return GASObject::SetMember(envArg, nameArg, valArg, flagsArg);
}

// FUNCTION: 0x0093A830
void GASEnvironment::AddLocal(const GASString &name, const GASValue &value)
{
    GPtr<GASLocalFrame> frame = LocalFrames[LocalFrames.size() - 1];
    if (frame)
        frame->Variables.set_CaseCheck(name, value, IsCaseSensitive());
}

// FUNCTION: 0x0093A890
void GASEnvironment::DeclareLocal(const GASString &varnameArg)
{
    if (LocalFrames.size() == 0)
        return;
    if (!LocalFrames[LocalFrames.size() - 1])
        return;

    GASValue *valueVar = FindLocal(varnameArg);
    if (!valueVar)
    {

        GASSERT(varnameArg.GetSize() > 0);

        AddLocal(varnameArg, GASValue());
    }
    else
    {
    }
}

// FUNCTION: 0x0093A8F0
GASObject *GASEnvironment::OperatorNew(const GASFunctionRef &constructorArg, int nargsArg, int argsTopOffArg)
{
    GASValue newObjValVar;

    if (argsTopOffArg < 0)
        argsTopOffArg = GetTopIndex();

    if (nargsArg == 1 && constructorArg == GetConstructor(GASBuiltin_Object))
    {
        const GASValue &valVar = Top();
        GASValue objValVar;
        if (valVar.IsNumber() || valVar.IsBoolean() || valVar.IsString())
        {
            objValVar = PrimitiveToTempObject(0);
        }
        else if (valVar.IsObject() || valVar.IsCharacter())
        {
            objValVar = valVar;
        }
        if (!objValVar.IsUndefined())
        {
            GASObject *pobjVar = objValVar.ToObject(this);
            if (pobjVar)
                pobjVar->AddRef();
            return pobjVar;
        }
    }

    GPtr<GASObject> newObjVar;

    GASValue prototypeValVar;
    if (!constructorArg->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin_prototype), &prototypeValVar))
    {
        GPtr<GASObject> obj = GetGC()->GetPrototype(GASBuiltin_Object);
        prototypeValVar.SetAsObject(obj);
    }

    GASObject *pprotoVar = prototypeValVar.ToObject(this);
    GASFunctionRef ctorVar = constructorArg;
    GASValue ctorValVar;
    if (pprotoVar && pprotoVar->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin___constructor__), &ctorValVar))
    {
        if (ctorValVar.IsFunction() && !ctorValVar.ToFunction(this).IsNull())
        {
            ctorVar = ctorValVar.ToFunction(this);
        }
    }

    newObjVar = *ctorVar->CreateNewObject(this);
    if (newObjVar)
    {
        newObjVar->Set__proto__(GetSC(), prototypeValVar.ToObject(this));
        newObjVar->Set__constructor__(GetSC(), constructorArg);
    }
    else
    {
        GASString className = GetGC()->FindClassName(this, constructorArg.GetObjectPtr());
        GASString realClassName = GetGC()->FindClassName(this, ctorVar.GetObjectPtr());
        LogScriptError("Error: %s::CreateNewObject returned NULL during creation "
                       "of %s class instance.\n",
                       realClassName.ToCStr(), className.ToCStr());
        return NULL;
    }

    GASValue resultVar;
    GAS_Invoke(constructorArg, &resultVar, newObjVar.GetPtr(), this, nargsArg, argsTopOffArg, 0);
    newObjVar->AddRef();
    return newObjVar.GetPtr();
}

// FUNCTION: 0x0093ACF0
GASObject *GASEnvironment::OperatorNew(GASObject *package, const GASString &className, int nargs, int argsTopOff)
{
    GASValue value;
    if (package->GetMember(this, className, &value) && value.IsFunction())
        return OperatorNew(value.ToFunction(this), nargs, argsTopOff);
    return 0;
}

// FUNCTION: 0x0093AD80 GASGlobalContext::AddBuiltinClassRegistry<GASArrayCtorFunction>

// FUNCTION: 0x0093AE20 GASGlobalContext::AddBuiltinClassRegistry<GASNumberCtorFunction>

// FUNCTION: 0x0093AEC0 GASGlobalContext::AddBuiltinClassRegistry<GASStringCtorFunction>

// FUNCTION: 0x0093AF60 GASGlobalContext::AddBuiltinClassRegistry<GASBooleanCtorFunction>

// FUNCTION: 0x0093B000 GASGlobalContext::AddBuiltinClassRegistry<GASSoundCtorFunction>

// FUNCTION: 0x0093B0A0 GASGlobalContext::AddBuiltinClassRegistry<GASColorCtorFunction>

// FUNCTION: 0x0093B140 GASGlobalContext::AddBuiltinClassRegistry<GASButtonCtorFunction>

// FUNCTION: 0x0093B1E0 GASGlobalContext::AddBuiltinClassRegistry<GASMovieClipLoaderCtorFunction>

// FUNCTION: 0x0093B280 GASGlobalContext::AddBuiltinClassRegistry<GASLoadVarsLoaderCtorFunction>

// FUNCTION: 0x0093B320 GASGlobalContext::AddBuiltinClassRegistry<GASStageCtorFunction>

// FUNCTION: 0x0093B3C0 GASGlobalContext::AddBuiltinClassRegistry<GASSelectionCtorFunction>

// FUNCTION: 0x0093B460 GASGlobalContext::AddBuiltinClassRegistry<GASAsBroadcasterCtorFunction>

// FUNCTION: 0x0093B500 GASGlobalContext::AddBuiltinClassRegistry<GASMouseCtorFunction>

// FUNCTION: 0x0093B5A0 GASGlobalContext::AddBuiltinClassRegistry<GASTextFieldCtorFunction>

// FUNCTION: 0x0093B640 GASGlobalContext::AddBuiltinClassRegistry<GASTextFormatCtorFunction>

// FUNCTION: 0x0093B6E0 GASGlobalContext::AddBuiltinClassRegistry<GASDateCtorFunction>

// FUNCTION: 0x0093B780 GASGlobalContext::AddBuiltinClassRegistry<GASTransformCtorFunction>

// FUNCTION: 0x0093B820 GASGlobalContext::AddBuiltinClassRegistry<GASMatrixCtorFunction>

// FUNCTION: 0x0093B8C0 GASGlobalContext::AddBuiltinClassRegistry<GASPointCtorFunction>

// FUNCTION: 0x0093B960 GASGlobalContext::AddBuiltinClassRegistry<GASRectangleCtorFunction>

#ifdef GFC_XML_EXPOSED
#ifdef GFC_USE_XML
#endif
#endif
#ifdef GFC_OS_WIN32
#define snprintf _snprintf
#endif
#ifdef GFC_OS_WII
#pragma opt_usedef_mem_limit 250
#endif

// The two-argument local lookup: copies the value when both it and the
// destination exist.

// FUNCTION: 0x0093BA00 GASGlobalContext::AddBuiltinClassRegistry<GASColorTransformCtorFunction>

// FUNCTION: 0x0093BAA0 GASGlobalContext::AddBuiltinClassRegistry<GASCapabilitiesCtorFunction>

// FUNCTION: 0x0093BB40 GASGlobalContext::AddBuiltinClassRegistry<GASImeCtorFunction>

// FUNCTION: 0x0093BBE0 GASGlobalContext::AddBuiltinClassRegistry<GASExternalInterfaceCtorFunction>

// FUNCTION: 0x0093BC80 GASGlobalContext::AddBuiltinClassRegistry<GASBitmapDataCtorFunction>

// FUNCTION: 0x0093BD20
GASObject *GASEnvironment::OperatorNewRaw(const GASString &className, int nargs, int argsTopOff)
{
    return OperatorNew(GetGC()->pGlobal, className, nargs, argsTopOff);
}

// FUNCTION: 0x0093BD70 GASMovieClipObject::`scalar deleting destructor'

// FUNCTION: 0x0093BD90
bool GASKeyAsObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue *val)
{
    if (penv && name == penv->GetBuiltin(GASBuiltin__listeners))
    {
        GPtr<GASArrayObject> arrayObj = *static_cast<GASArrayObject *>(
            penv->OperatorNew(penv->GetGC()->pGlobal, penv->GetBuiltin(GASBuiltin_Array)));
        if (arrayObj)
        {
            for (UPInt i = 0, n = Listeners.size(); i < n; ++i)
            {
                GPtr<GRefCountBaseImpl> listenerRef = ListenerWeakRefs[i];
                if (listenerRef)
                {
                    GASObjectInterface *listener = Listeners[i];
                    GASValue listenerVal;
                    if (!listener->IsASCharacter())
                    {
                        GASObject *pobj = static_cast<GASObject *>(listener);
                        listenerVal.SetAsObject(pobj);
                    }
                    else
                        listenerVal.SetAsCharacter(listener->ToASCharacter());
                    arrayObj->PushBack(listenerVal);
                }
            }
        }
        val->SetAsObject(arrayObj);
    }
    return GASObject::GetMember(penv, name, val);
}

// Creates the global object, its built-ins, the initial prototypes and packages.
// FUNCTION: 0x0093BF20
GASGlobalContext::GASGlobalContext(GFxMovieRoot *movie)
{
    pMovieRoot = movie;
    GASStringContext sc(this, 8);
    pGlobal = *new GASGlobalObject(this);

    GASFunctionRef objectCtor(*new GASObjectCtorFunction(&sc));
    GASFunctionRef movieCtor(*new GASMovieClipCtorFunction(GASMovieClipProto::GlobalCtor));
    GASFunctionRef functionCtor(*new GASFunctionCtorFunction(&sc));
    GPtr<GASObject> objectProto = *new GASObjectProto(&sc, objectCtor);
    GPtr<GASObject> movieProto = *new GASMovieClipProto(&sc, objectProto, movieCtor);
    GPtr<GASObject> functionProto = *new GASFunctionProto(&sc, objectProto, functionCtor);
    functionCtor->Set__proto__(&sc, functionProto);
    Prototypes.add(GASBuiltin_Object, objectProto);
    Prototypes.add(GASBuiltin_MovieClip, movieProto);
    Prototypes.add(GASBuiltin_Function, functionProto);

    pGlobal->SetConstMemberRaw(&sc, "trace", GASValue(GAS_GlobalTrace));
    pGlobal->SetConstMemberRaw(&sc, "parseInt", GASValue(GAS_GlobalParseInt));
    pGlobal->SetConstMemberRaw(&sc, "parseFloat", GASValue(GAS_GlobalParseFloat));
    pGlobal->SetConstMemberRaw(&sc, "ifFrameLoaded", GASValue(GAS_GlobalIfFrameLoaded));
    pGlobal->SetConstMemberRaw(&sc, "isNaN", GASValue(GAS_GlobalIsNaN));
    pGlobal->SetConstMemberRaw(&sc, "isFinite", GASValue(GAS_GlobalIsFinite));
    pGlobal->SetConstMemberRaw(&sc, "imecommand", GASValue(GAS_GlobalIMECommand));
    pGlobal->SetConstMemberRaw(&sc, "setIMECandidateListStyle", GASValue(GAS_SetIMECandidateListStyle));
    pGlobal->SetConstMemberRaw(&sc, "getInputLanguage", GASValue(GAS_GetInputLanguage));
    pGlobal->SetConstMemberRaw(&sc, "showLanguageBar", GASValue(GAS_ShowLanguageBar));
    pGlobal->SetConstMemberRaw(&sc, "showStatusWindow", GASValue(GAS_ShowStatusWindow));
    pGlobal->SetConstMemberRaw(&sc, "getIMECandidateListStyle", GASValue(GAS_GetIMECandidateListStyle));
    pGlobal->SetMemberRaw(&sc, GetBuiltin(GASBuiltin_Object), GASValue(objectCtor));
    pGlobal->SetMemberRaw(&sc, GetBuiltin(GASBuiltin_Function), GASValue(functionCtor));
    pGlobal->SetMemberRaw(&sc, GetBuiltin(GASBuiltin_MovieClip), GASValue(movieCtor));
    pGlobal->SetConstMemberRaw(&sc, "ASSetPropFlags", GASValue(GAS_GlobalASSetPropFlags));
    pGlobal->SetConstMemberRaw(&sc, "ASnative", GASValue(GAS_GlobalASnative));
    GPtr<GASObject> math = *GFxAction_CreateMathGlobalObject(&sc);
    pGlobal->SetMemberRaw(&sc, GetBuiltin(GASBuiltin_Math), math.GetPtr());
    GPtr<GASObject> key = *GASKeyAsObject::CreateGlobalObject(&sc, movie);
    pGlobal->SetMemberRaw(&sc, GetBuiltin(GASBuiltin_Key), key.GetPtr());
    pGlobal->SetConstMemberRaw(&sc, "escape", GASValue(GAS_GlobalEscape));
    pGlobal->SetConstMemberRaw(&sc, "unescape", GASValue(GAS_GlobalUnescape));
    pGlobal->SetConstMemberRaw(&sc, "escapeSpecialHTML", GASValue(GAS_GlobalEscapeSpecialHTML));
    pGlobal->SetConstMemberRaw(&sc, "unescapeSpecialHTML", GASValue(GAS_GlobalUnescapeSpecialHTML));
    pGlobal->SetConstMemberRaw(&sc, "updateAfterEvent", GASValue(EmptyNativeConstructor));
    pGlobal->SetConstMemberRaw(&sc, "setInterval", GASValue(GASIntervalTimer::SetInterval));
    pGlobal->SetConstMemberRaw(&sc, "clearInterval", GASValue(GASIntervalTimer::ClearInterval));
    pGlobal->SetConstMemberRaw(&sc, "setTimeout", GASValue(GASIntervalTimer::SetTimeout));
    pGlobal->SetConstMemberRaw(&sc, "clearTimeout", GASValue(GASIntervalTimer::ClearTimeout));

    AddBuiltinClassRegistry<GASBuiltin_Array, GASArrayCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Number, GASNumberCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_String, GASStringCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Boolean, GASBooleanCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Sound, GASSoundCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Color, GASColorCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Button, GASButtonCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_MovieClipLoader, GASMovieClipLoaderCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_LoadVars, GASLoadVarsLoaderCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Stage, GASStageCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Selection, GASSelectionCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_AsBroadcaster, GASAsBroadcasterCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Mouse, GASMouseCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_TextField, GASTextFieldCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_TextFormat, GASTextFormatCtorFunction>(&sc, pGlobal);
    AddBuiltinClassRegistry<GASBuiltin_Date, GASDateCtorFunction>(&sc, pGlobal);
    FlashGeomPackage = AddPackage(&sc, pGlobal, objectProto, "flash.geom");
    AddBuiltinClassRegistry<GASBuiltin_Transform, GASTransformCtorFunction>(&sc, FlashGeomPackage);
    AddBuiltinClassRegistry<GASBuiltin_Matrix, GASMatrixCtorFunction>(&sc, FlashGeomPackage);
    AddBuiltinClassRegistry<GASBuiltin_Point, GASPointCtorFunction>(&sc, FlashGeomPackage);
    AddBuiltinClassRegistry<GASBuiltin_Rectangle, GASRectangleCtorFunction>(&sc, FlashGeomPackage);
    AddBuiltinClassRegistry<GASBuiltin_ColorTransform, GASColorTransformCtorFunction>(&sc, FlashGeomPackage);
    SystemPackage = AddPackage(&sc, pGlobal, objectProto, "System");
    AddBuiltinClassRegistry<GASBuiltin_Capabilities, GASCapabilitiesCtorFunction>(&sc, SystemPackage);
    AddBuiltinClassRegistry<GASBuiltin_IME, GASImeCtorFunction>(&sc, SystemPackage);
    FlashExternalPackage = AddPackage(&sc, pGlobal, objectProto, "flash.external");
    AddBuiltinClassRegistry<GASBuiltin_ExternalInterface, GASExternalInterfaceCtorFunction>(&sc, FlashExternalPackage);
    FlashDisplayPackage = AddPackage(&sc, pGlobal, objectProto, "flash.display");
    AddBuiltinClassRegistry<GASBuiltin_BitmapData, GASBitmapDataCtorFunction>(&sc, FlashDisplayPackage);
    InitStandardMembers();
    struct MemberVisitor : GASObjectInterface::MemberVisitor
    {
        GPtr<GASObject> obj;
        GASStringContext *psc;

        // FUNCTION: 0x00933270
        __declspec(noinline) MemberVisitor(GASStringContext *context, GASObject *object) : obj(object), psc(context)
        {
        }

        virtual void Visit(const GASString &nameArg, const GASValue &valArg, UByte flagsArg)
        {
            GUNUSED(valArg);
            obj->SetMemberFlags(psc, nameArg, (UByte)(flagsArg | GASPropFlags::PropFlag_DontEnum));
        }
    } visitor(&sc, pGlobal);
    pGlobal->VisitMembers(&sc, &visitor, GASObjectInterface::VisitMember_DontEnum);
}

// FUNCTION: 0x0093CC30
void GASEnvironment::SetLocal(const GASString &name, const GASValue &value)
{
    if (LocalFrames.size() && LocalFrames[LocalFrames.size() - 1])
    {
        GASValue *local = FindLocal(name);
        if (!local)
            AddLocal(name, value);
        else
            *local = value;
    }
}

// Looks up a stack value and constructs the corresponding object value.
// From src/ThirdParty_Scaleform/0x0093CC80_FUN_0093CC80.cpp
// FUNCTION: 0x0093CC80
GASValue GASEnvironment::PrimitiveToTempObject(int index)
{
    GASValue &v = Top(index);
    GASBuiltinType type;
    UInt8 vt = v.GetType();
    switch (vt)
    {
    case GASValue::BOOLEAN:
        type = GASBuiltin_Boolean;
        break;
    case GASValue::STRING:
        type = GASBuiltin_String;
        break;
    default:
        switch (vt)
        {
        case GASValue::NUMBER:
            type = GASBuiltin_Number;
            break;
        default:
            if (vt == GASValue::INTEGER)
            {
                type = GASBuiltin_Number;
                break;
            }
            return GASValue();
        }
        break;
    }
    GPtr<GASObject> obj = *OperatorNew(GetGC()->pGlobal, GetBuiltin(type), 1, GetTopIndex() - index);
    return GASValue(obj);
}

// FUNCTION: 0x0093CD50
bool GASEnvironment::GetVariableRaw(const GetVarParams *pparams) const
{
    if (!pparams->pResult)
        return false;

    if (pparams->pOwner)
        *pparams->pOwner = 0;

    if (pparams->pWithStack)
    {
        for (int i = (int)pparams->pWithStack->size() - 1; i >= 0; i--)
        {
            GASObjectInterface *obj = (*pparams->pWithStack)[i].GetObjectInterface();

            if (obj == NULL)
            {
                return false;
            }

            if (obj && obj->GetMember(const_cast<GASEnvironment *>(this), *pparams->pVarName, pparams->pResult))
            {
                if (pparams->pOwner)
                {
                    if (obj->IsASCharacter())
                        pparams->pOwner->SetAsCharacter((GFxASCharacter *)obj);
                    else
                        pparams->pOwner->SetAsObject((GASObject *)obj);
                }
                return true;
            }
        }
    }

    if (!(pparams->ExcludeFlags & IgnoreLocals))
    {
        if (FindLocalValue(this, *pparams->pVarName, pparams->pResult))
        {
            return true;
        }
        else if (GetVersion() >= 5)
        {
            if (GetBuiltin(GASBuiltin_arguments).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
            {
                GASLocalFrame *pLocFr = GetTopLocalFrame(0);
                if (pLocFr)
                {
                    GASStringContext *psc = GetSC();
                    GPtr<GASArrayObject> pargArray = *new GASArrayObject(const_cast<GASEnvironment *>(this));
                    pargArray->Resize(pLocFr->CallNArgs);
                    for (int i = 0; i < pLocFr->CallNArgs; i++)
                        pargArray->SetElement(i, *pLocFr->GetArg(i));

                    const_cast<GASEnvironment *>(this)->AddLocal(psc->GetBuiltin(GASBuiltin_arguments),
                                                                 GASValue(pargArray.GetPtr()));
                    pargArray->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_callee), pLocFr->CallValue0,
                                            GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                                GASPropFlags::PropFlag_ReadOnly);
                    pargArray->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin_caller), pLocFr->CallValue1,
                                            GASPropFlags::PropFlag_DontEnum | GASPropFlags::PropFlag_DontDelete |
                                                GASPropFlags::PropFlag_ReadOnly);
                    pparams->pResult->SetAsObject(pargArray);
                    return true;
                }
            }
            else if (GetVersion() >= 6)
            {
                if (GetBuiltin(GASBuiltin_super).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
                {
                    GASLocalFrame *pLocFr = GetTopLocalFrame(0);
                    if (pLocFr && pLocFr->SuperThis)
                    {
                        GASObjectInterface *const iobj = pLocFr->SuperThis;
                        GPtr<GASObject> superObj;
                        GPtr<GASObject> proto = iobj->Get__proto__();

                        if (proto)
                        {
                            GASValue thisVal;
                            GetVarParams thisParams;
                            thisParams.pVarName = &GetBuiltin(GASBuiltin_this);
                            thisParams.pResult = &thisVal;
                            thisParams.pWithStack = pparams->pWithStack;
                            thisParams.ppLastTarget = 0;
                            thisParams.pOwner = 0;
                            thisParams.ExcludeFlags = 0;
                            GetVariable(&thisParams);

                            GASFunctionRef __ctor__ = proto->Get__constructor__(GetSC());

                            superObj =
                                *new GASSuperObject(proto->Get__proto__(), thisVal.ToObjectInterface(this), __ctor__);

                            pparams->pResult->SetAsObject(superObj);

                            const_cast<GASEnvironment *>(this)->SetLocal(GetBuiltin(GASBuiltin_super),
                                                                         *pparams->pResult);
                            return true;
                        }
                    }
                }
            }
        }

        if (GetBuiltin(GASBuiltin_this).CompareBuiltIn_CaseCheck(*pparams->pVarName, IsCaseSensitive()))
        {
            pparams->pResult->SetAsCharacter(Target);
            return true;
        }
    }

    if (!Target)
        return false;
    if (Target->GetMemberRaw(GetSC(), *pparams->pVarName, pparams->pResult))
    {
        if (pparams->pOwner)
            *pparams->pOwner = Target;
        return true;
    }

    GASObject *global = GetGC()->pGlobal;
    if (!(pparams->ExcludeFlags & IgnoreContainers))
    {
        if (pparams->pVarName->GetLength() > 0 && (*pparams->pVarName)[0] == '_')
        {
            if (IsCaseSensitive())
            {
                if (GetBuiltin(GASBuiltin__root) == *pparams->pVarName)
                {
                    pparams->pResult->SetAsCharacter(Target->GetASRootMovie());
                    return true;
                }
                else if (GetBuiltin(GASBuiltin__global) == *pparams->pVarName)
                {
                    pparams->pResult->SetAsObject(global);
                    return true;
                }
            }
            else
            {
                if (GetBuiltin(GASBuiltin__root).CompareBuiltIn_CaseInsensitive(*pparams->pVarName))
                {
                    pparams->pResult->SetAsCharacter(Target->GetASRootMovie());
                    return true;
                }
                else if (GetBuiltin(GASBuiltin__global).CompareBuiltIn_CaseInsensitive(*pparams->pVarName))
                {
                    pparams->pResult->SetAsObject(global);
                    return true;
                }
            }

            const char *tail = 0;
            SInt level = GFxMovieRoot::ParseLevelName(pparams->pVarName->ToCStr(), &tail, IsCaseSensitive());
            if ((level != -1) && !*tail)
            {
                GFxASCharacter *lm = Target->GetLevelMovie(level);
                if (lm)
                {
                    pparams->pResult->SetAsCharacter(lm);
                    return true;
                }
                return false;
            }
        }
    }

    if (global && global->GetMember(const_cast<GASEnvironment *>(this), *pparams->pVarName, pparams->pResult))
    {
        if (pparams->pOwner)
            *pparams->pOwner = global;
        return true;
    }

    if (!(pparams->ExcludeFlags & NoLogOutput))
        LogAction("GetVariableRaw(\"%s\") failed, returning UNDEFINED.\n", pparams->pVarName->ToCStr());
    return false;
}

// Resolves a dotted or slash-delimited ActionScript variable/target path in
// GASEnvironment.
// FUNCTION: 0x0093D340
bool GASEnvironment::FindVariable(const GetVarParams *pparams, bool onlyTargets, GASString *varName) const
{
    const GASEnvironment *env = this;
    if (pparams->pVarName->IsEmpty())
    {
        if (pparams->pResult)
            pparams->pResult->SetAsCharacter(env->GetTarget());
        return true;
    }

    GASValue current;
    bool currentFound = false;
    const char *p = pparams->pVarName->ToCStr();
    size_t length = pparams->pVarName->GetSize();
    static const char *onlySlashesDelim = ":/";
    static const char *const regularDelim = ":./";
    const char *delim = regularDelim;

    if (pparams->pOwner)
        pparams->pOwner->SetUndefined();
    if (pparams->ppLastTarget)
        *pparams->ppLastTarget = 0;

    if (*p == '/')
    {
        current.SetAsCharacter(env->GetTarget()->GetASRootMovie());
        currentFound = true;
        p++;
        length--;
        delim = onlySlashesDelim;
        if (pparams->pOwner)
            *pparams->pOwner = current;
    }
    else if (*p == '.')
    {
        delim = onlySlashesDelim;
    }

    StringTokenizer parser(env->GetSC(), p, length, delim);
    char sep = 0;

    bool first_token = true;
    while (parser.NextToken(&sep))
    {
        const GASString &token = parser.GetToken();

        if (token.GetSize())
        {
            if (varName)
            {
                *varName = token;
            }
            GASValue member;
            bool memberFound = false;
            if (current.IsCharacter() || (!currentFound && GAS_IsRelativePathToken(env->GetSC(), token)))
            {
                if (!currentFound)
                {
                    if (pparams->pWithStack && pparams->pWithStack->size() > 0)
                    {
                        GASObjectInterface *pobj =
                            (*pparams->pWithStack)[pparams->pWithStack->size() - 1].GetObjectInterface();
                        if (pobj->IsASCharacter())
                            current.SetAsCharacter(pobj->ToASCharacter());
                    }
                    if (current.IsUndefined())
                        current.SetAsCharacter(env->GetTarget());
                    currentFound = true;
                }
                GFxASCharacter *pm = current.ToASCharacter(env)->GetRelativeTarget(token, first_token);
                if (pm)
                {
                    member.SetAsCharacter(pm);
                    memberFound = true;
                }
            }
            if (!memberFound)
            {
                if (!currentFound)
                {
                    GASEnvironment::GetVarParams rawParams;
                    rawParams.pVarName = &token;
                    rawParams.pResult = &member;
                    rawParams.pWithStack = pparams->pWithStack;
                    rawParams.ppLastTarget = 0;
                    rawParams.pOwner = 0;
                    rawParams.ExcludeFlags = 0;
                    memberFound = env->GetVariableRaw(&rawParams);
                }
                else
                {
                    if (!current.IsObject() && !current.IsCharacter() && !current.IsFunction())
                    {
                        member.SetUndefined();
                        memberFound = false;
                    }
                    else
                    {
                        GASObjectInterface *piobj = current.ToObjectInterface(env);
                        if (piobj)
                        {
                            memberFound = piobj->GetMember(const_cast<GASEnvironment *>(env), token, &member);
                            if (!memberFound)
                            {
                                member.SetUndefined();
                                memberFound = false;
                            }
                        }
                    }
                }
            }
            if (pparams->pOwner)
                *pparams->pOwner = current;
            if ((onlyTargets && !member.IsCharacter()) || !memberFound)
            {
                current.SetUndefined();
                currentFound = false;
                if (parser.NextToken(&sep))
                {
                    if (pparams->pOwner)
                        pparams->pOwner->SetUndefined();
                    if (pparams->ppLastTarget)
                        *pparams->ppLastTarget = 0;
                    if (varName)
                        *varName = env->GetBuiltin(GASBuiltin_empty_);
                }
                break;
            }

            current = member;
            currentFound = memberFound;
        }
        if (delim == onlySlashesDelim)
        {
            if (sep == ':')
            {
                delim = parser.SetDelimiters(regularDelim);
                if (pparams->ppLastTarget && current.IsCharacter())
                    *pparams->ppLastTarget = current.ToASCharacter(env);
                goto next_token;
            }
        }
        else if (sep == '.')
        {
            if (pparams->ppLastTarget && current.IsCharacter())
                *pparams->ppLastTarget = current.ToASCharacter(env);
            goto next_token;
        }
        if (sep == '/')
        {
            delim = parser.SetDelimiters(onlySlashesDelim);
        }
    next_token:
        first_token = false;
    }
    if (pparams->ppLastTarget && current.IsCharacter())
    {
        *pparams->ppLastTarget = current.ToASCharacter(env);
    }
    if (pparams->pOwner &&
        (!pparams->pOwner->IsObject() && !pparams->pOwner->IsCharacter() && !pparams->pOwner->IsFunction()))
    {
        pparams->pOwner->SetUndefined();
    }
    if (!currentFound)
        return false;
    if (pparams->pResult)
        *pparams->pResult = current;
    return true;
}

// FUNCTION: 0x0093D7E0
bool GASEnvironment::GetVariable(const GASString &varname, GASValue *presult,
                                 const GTL::garray<GASWithStackEntry> *pwithStack, GFxASCharacter **ppnewTarget,
                                 GASValue *powner, UInt excludeFlags) const
{
    bool result;
    {
        GetVarParams params;
        params.pVarName = &varname;
        params.pResult = presult;
        params.pWithStack = pwithStack;
        params.ppLastTarget = ppnewTarget;
        params.pOwner = powner;
        params.ExcludeFlags = excludeFlags;
        result = GetVariable(&params);
    }
    if (result && presult->IsProperty())
    {
        GASObjectInterface *pthisObj = NULL;
        GPtr<GFxASCharacter> pthisChar;
        GASValue thisVal;
        GetVarParams params;
        params.pVarName = &GetBuiltin(GASBuiltin_this);
        params.pResult = &thisVal;
        params.pWithStack = pwithStack;
        params.ppLastTarget = NULL;
        params.pOwner = NULL;
        params.ExcludeFlags = 0;
        if (GetVariableRaw(&params))
        {
            pthisObj = thisVal.ToObject(this);
            pthisChar = thisVal.ToASCharacter(this);
        }
        else
            pthisChar = Target;
        presult->GetPropertyValue(const_cast<GASEnvironment *>(this),
                                  pthisChar ? static_cast<GASObjectInterface *>(pthisChar.GetPtr()) : pthisObj,
                                  presult);
    }
    else if (presult->IsResolveHandler())
    {
        GASObjectInterface *pthisObj = NULL;
        GPtr<GFxASCharacter> pthisChar;
        GASValue thisVal;
        if (GetVariable(GetBuiltin(GASBuiltin_this), &thisVal, pwithStack))
        {
            pthisObj = thisVal.ToObject(this);
            pthisChar = thisVal.ToASCharacter(this);
        }
        else
            pthisChar = Target;
        GASFunctionRef resolveHandler = presult->ToResolveHandler();
        GASEnvironment *env = const_cast<GASEnvironment *>(this);
        env->Push(varname);
        presult->SetUndefined();
        {
            GASFnCall fn(presult, pthisChar ? static_cast<GASObjectInterface *>(pthisChar.GetPtr()) : pthisObj, env, 1,
                         env->GetTopIndex());
            resolveHandler.Invoke(fn);
        }
        env->Drop1();
    }
    return result;
}

// FUNCTION: 0x0093DA90
bool GASEnvironment::SetVariable(const GASString &varnameArg, const GASValue &valArg,
                                 const GTL::garray<GASWithStackEntry> *withStackArg, bool doDisplayErrorsArg)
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
            GASObjectInterface *objVar = ownerVar.ToObjectInterface(this);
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

// FUNCTION: 0x0093DC70
bool GAS_InvokeParsed(const char *methodName, GASValue *result, GASObjectInterface *pthis, GASEnvironment *penv,
                      const char *methodArgFmt, va_list args)
{
    if (!methodName || *methodName == '\0')
        return false;

    GFxASCharacter *newTarget = 0;
    GASValue method, owner;
    if (!penv->GetVariable(penv->CreateString(methodName), &method, NULL, &newTarget, &owner))
    {
        penv->LogScriptError("Error: Can't find method '%s' to invoke.\n", methodName);
        return false;
    }

    GASFunctionRef func = method.ToFunction(penv);
    if (func == NULL)
    {
        penv->LogScriptError("Error: Invoked method '%s' is not a function\n", methodName);
        return false;
    }

    if (owner.IsCharacter() || owner.IsObject())
        pthis = owner.ToObjectInterface(penv);
    else if (newTarget)
        pthis = static_cast<GASObjectInterface *>(newTarget);

    return GAS_InvokeParsed(method, result, pthis, penv, methodArgFmt, args, methodName);
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0093DDF0
bool GAS_Invoke(const char *methodName, GASValue *result, GASObjectInterface *pthis, GASEnvironment *penv, int numArgs,
                int firstArgBottomIndex)
{
    if (!methodName || *methodName == '\0')
        return false;

    GFxASCharacter *newTarget = 0;
    GASValue method, owner;
    if (!penv->GetVariable(penv->CreateString(methodName), &method, NULL, &newTarget, &owner))
    {
        penv->LogScriptError("Error: Can't find method '%s' to invoke.\n", methodName);
        return false;
    }

    GASFunctionRef func = method.ToFunction(penv);
    if (func == NULL)
    {
        penv->LogScriptError("Error: Invoked method '%s' is not a function\n", methodName);
        return false;
    }

    if (owner.IsCharacter() || owner.IsObject())
        pthis = owner.ToObjectInterface(penv);
    else if (newTarget)
        pthis = static_cast<GASObjectInterface *>(newTarget);

    return GAS_Invoke(method, result, pthis, penv, numArgs, firstArgBottomIndex, methodName);
}

// FUNCTION: 0x0093DF70
void GASActionBuffer::Execute(GASEnvironment *env, int StartPc, int ExecBytes, GASValue *retval,
                              const GTL::garray<GASWithStackEntry> &InitialWithStack, ExecuteType execType)
{
    GASSERT(env);

    int tryBlocksCount = 0;
    ++env->ExecDepth;
    GTL::garray<GASWithStackEntry> WithStack(InitialWithStack);

    UInt version = env->GetTarget()->GetVersion();
    bool isFunc2 = (execType == Exec_Function2);

    const UByte *Buffer = GetBufferPtr();
    int hack00 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack01 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack02 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack03 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack04 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack05 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack06 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack07 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack08 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack09 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack10 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack11 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack12 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack13 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack14 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack15 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack16 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack17 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack18 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack19 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack20 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack21 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack22 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack23 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack24 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack25 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack26 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack27 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack28 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack29 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack30 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack31 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack32 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack33 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count
    int hack34 = 0; // HACK(0x0093DF70): SIB base/index order depends on the outer-scope local count

    bool isOrigTargetValid = env->IsTargetValid();
    GFxASCharacter *poriginalTarget = env->GetTarget();

    GFxActionLogger log(poriginalTarget, pBufferData->GetFileName());
    const bool verboseAction = log.IsVerboseAction();
    const bool verboseActionErrors = log.IsVerboseActionErrors();

    class ASLoggerHelper
    {
        GASEnvironment *pEnv;
        GFxActionLogger *pOldLogger;

      public:
        ASLoggerHelper(GASEnvironment *penv, GFxActionLogger *plog)
        {
            pEnv = penv;
            pOldLogger = penv->GetASLogger();
            penv->SetASLogger(plog);
        }
        ~ASLoggerHelper()
        {
            pEnv->SetASLogger(pOldLogger);
        }
    } logHelper(env, &log);

    if (verboseAction)
        log.LogAction("\n");

    int len = (int)GetLength();
    int StopPc = StartPc + (ExecBytes < len ? ExecBytes : len);

    for (int pc = StartPc; pc < StopPc;)
    {
        while (WithStack.size() > 0 && pc >= WithStack.back().BlockEndPc)
        {
            WithStack.resize(WithStack.size() - 1);
        }

        int NextPc;
        int actionId = Buffer[pc];
        if ((actionId & 0x80) == 0)
        {
            NextPc = pc + 1;
            if (verboseAction)
            {
                log.LogAction("EX: %4.4X\t", pc);
                log.LogDisasm(&Buffer[pc]);
            }

            switch (actionId)
            {
            default:
                break;

            case 0x00:
                return;

            case 0x04:
                if (env->IsTargetValid())
                    env->GetTarget()->GotoFrame(env->GetTarget()->GetCurrentFrame() + 1);
                break;

            case 0x05:
                if (env->IsTargetValid())
                    env->GetTarget()->GotoFrame(env->GetTarget()->GetCurrentFrame() - 1);
                break;

            case 0x06:
                if (env->IsTargetValid())
                    env->GetTarget()->SetPlayState(GFxMovie::Playing);
                break;

            case 0x07:
                if (env->IsTargetValid())
                    env->GetTarget()->SetPlayState(GFxMovie::Stopped);
                break;

            case 0x08:
            case 0x09:
                break;

            case 0x0A:
                env->Top1().Add(env, env->Top());
                env->Drop1();
                break;

            case 0x0B:
                env->Top1().Sub(env, env->Top());
                env->Drop1();
                break;

            case 0x0C:
                env->Top1().Mul(env, env->Top());
                env->Drop1();
                break;

            case 0x0D:
                env->Top1().Div(env, env->Top());
                env->Drop1();
                break;

            case 0x0E:
                env->Top1().SetBool(env->Top1().IsEqual(env, env->Top()));
                env->Drop1();
                break;

            case 0x0F:
                env->Top1() = env->Top1().Compare(env, env->Top(), -1);
                env->Drop1();
                break;

            case 0x10:
                env->Top1().SetBool(env->Top1().ToBool(env) && env->Top().ToBool(env));
                env->Drop1();
                break;

            case 0x11:
                env->Top1().SetBool(env->Top1().ToBool(env) || env->Top().ToBool(env));
                env->Drop1();
                break;

            case 0x12: {
                GASValue &topVal = env->Top();
                if (topVal.GetType() == GASValue::BOOLEAN)
                    topVal.V.BooleanValue = !topVal.V.BooleanValue;
                else if (topVal.GetType() == GASValue::UNDEFINED)
                {
                    topVal.T.Type = GASValue::BOOLEAN;
                    topVal.V.BooleanValue = true;
                }
                else
                    topVal.SetBool(!topVal.ToBool(env));
                break;
            }

            case 0x13:
                env->Top1().SetBool(env->Top1().ToStringVersioned(env, version) ==
                                    env->Top().ToStringVersioned(env, version));
                env->Drop1();
                break;

            case 0x14:
                env->Top().SetInt(env->Top().ToStringVersioned(env, version).GetLength());
                break;

            case 0x15: {
                GASString retVal(GASStringProto::StringSubstring(env->Top(2).ToStringVersioned(env, version),
                                                                 env->Top1().ToInt32(env) - 1,
                                                                 env->Top().ToInt32(env)));
                env->Drop2();
                env->Top().SetString(retVal);
                break;
            }

            case 0x17:
                env->Drop1();
                break;

            case 0x18:
                env->Top().SetInt(env->Top().ToInt32(env));
                break;

            case 0x1C: {
                GASValue &variable = env->Top();
                GASString varString(variable.ToString(env));

                if (env->IsCaseSensitive())
                {
                    if (varString == env->GetBuiltin(GASBuiltin_NaN))
                        variable.SetNumber(GASNumberUtil::NaN());
                    else if (varString == env->GetBuiltin(GASBuiltin_Infinity))
                        variable.SetNumber(GASNumberUtil::POSITIVE_INFINITY());
                    else if (varString == env->GetBuiltin(GASBuiltin_minusInfinity_))
                        variable.SetNumber(GASNumberUtil::NEGATIVE_INFINITY());
                    else
                    {
                        variable.SetUndefined();
                        env->GetVariable(varString, &variable, &WithStack);
                    }
                }
                else
                {
                    if (env->GetBuiltin(GASBuiltin_NaN).CompareBuiltIn_CaseInsensitive(varString))
                        variable.SetNumber(GASNumberUtil::NaN());
                    else if (env->GetBuiltin(GASBuiltin_Infinity).CompareBuiltIn_CaseInsensitive(varString))
                        variable.SetNumber(GASNumberUtil::POSITIVE_INFINITY());
                    else if (env->GetBuiltin(GASBuiltin_minusInfinity_).CompareBuiltIn_CaseInsensitive(varString))
                        variable.SetNumber(GASNumberUtil::NEGATIVE_INFINITY());
                    else
                    {
                        variable.SetUndefined();
                        env->GetVariable(varString, &variable, &WithStack);
                    }
                }

                if (verboseAction)
                {
                    GASString sv(variable.ToDebugString(env));
                    if (!variable.ToObjectInterface(env))
                        log.LogAction("-- get var: %s=%s\n", varString.ToCStr(), sv.ToCStr());
                    else
                        log.LogAction("-- get var: %s=%s at %p\n", varString.ToCStr(), sv.ToCStr(),
                                      variable.ToObjectInterface(env));
                }
                break;
            }

            case 0x1D: {
                env->SetVariable(env->Top1().ToString(env), env->Top(), &WithStack);
                if (verboseAction)
                {
                    GASString s1(env->Top1().ToDebugString(env));
                    log.LogAction("-- set var: %s \n", s1.ToCStr());
                }
                env->Drop2();
                break;
            }

            case 0x20: {
                GFxASCharacter *newTarget = NULL;
                GASValue targetVal = env->Top();

                if (targetVal.GetType() != GASValue::STRING && targetVal.GetType() != GASValue::CHARACTER)
                {
                    targetVal.SetString(targetVal.ToStringVersioned(env, version));
                }

                if (targetVal.GetType() == GASValue::STRING)
                {
                    if (targetVal.ToString(env).IsEmpty())
                    {
                        newTarget = poriginalTarget;
                    }
                    else
                    {
                        GASValue val;
                        env->GetVariable(env->Top().ToString(env), &val, &WithStack, &newTarget);
                        if (verboseAction)
                        {
                            GASString valStr = env->Top().ToDebugString(env);
                            if (newTarget && newTarget->IsASCharacter())
                                log.LogAction("-- ActionSetTarget2: %s (%d)\n", valStr.ToCStr(),
                                              newTarget->ToASCharacter()->GetId().GetIdIndex());
                            else
                                log.LogAction("-- ActionSetTarget2: %s - no target found\n", valStr.ToCStr());
                        }
                    }
                }
                else if (targetVal.GetType() == GASValue::CHARACTER)
                {
                    newTarget = env->Top().ToASCharacter(env);
                }

                if (newTarget == NULL)
                {
                    if (verboseActionErrors)
                    {
                        GASString valStr = targetVal.ToDebugString(env);
                        log.LogScriptError("Error: SetTarget2(tellTarget) with invalid target '%s'.\n",
                                           valStr.ToCStr());
                    }
                    env->SetInvalidTarget(poriginalTarget);
                }
                else
                {
                    env->SetTarget(newTarget);
                }

                env->Drop1();
                break;
            }

            case 0x21:
                env->Top1().ConvertToStringVersioned(env, version);
                env->Top1().StringConcat(env, env->Top().ToStringVersioned(env, version));
                env->Drop1();
                break;

            case 0x22: {
                GFxASCharacter *ptarget = env->FindTargetByValue(env->Top1());
                if (ptarget)
                {
                    GFxASCharacter::StandardMember member = (GFxASCharacter::StandardMember)env->Top().ToInt32(env);
                    ptarget->GetStandardMember(member, &env->Top1(), 1);
                }
                else
                {
                    env->Top1() = GASValue();
                }
                env->Drop1();
                break;
            }

            case 0x23: {
                GFxASCharacter *ptarget = env->FindTargetByValue(env->Top(2));
                if (ptarget)
                {
                    GFxASCharacter::StandardMember member = (GFxASCharacter::StandardMember)env->Top1().ToInt32(env);
                    ptarget->SetStandardMember(member, env->Top(), 1);
                }
                env->Drop3();
                break;
            }

            case 0x24: {
                GFxASCharacter *target = env->FindTargetByValue(env->Top(2));
                if (target)
                {
                    target->CloneDisplayObject(env->Top1().ToString(env), env->Top().ToInt32(env), NULL);
                }
                env->Drop3();
                break;
            }

            case 0x25: {
                GFxASCharacter *target = env->FindTargetByValue(env->Top());
                if (target)
                {
                    if (target->GetDepth() < 16384)
                    {
                        log.LogScriptWarning("removeMovieClip(\"%s\") failed - depth must be >= 0\n",
                                             target->GetName().ToCStr());
                        env->Drop1();
                        break;
                    }
                    target->RemoveDisplayObject();
                }
                env->Drop1();
                break;
            }

            case 0x26:
                GAS_GlobalTrace(GASFnCall(&env->Top(), 0, env, 1, env->GetTopIndex()));
                env->Drop1();
                break;

            case 0x27: {
                GFxMovieRoot::DragState st;
                bool lockCenter = env->Top1().ToBool(env);

                st.pCharacter = env->FindTargetByValue(env->Top());
                if (st.pCharacter == NULL)
                {
                    if (verboseActionErrors)
                    {
                        GASString s0(env->Top().ToDebugString(env));
                        log.LogScriptError("Error: StartDrag of invalid target '%s'.\n", s0.ToCStr());
                    }
                }

                st.Bound = env->Top(2).ToBool(env);
                if (st.Bound)
                {
                    st.BoundLT.x = GFC_PIXELS_TO_TWIPS((Float)env->Top(6).ToNumber(env));
                    st.BoundLT.y = GFC_PIXELS_TO_TWIPS((Float)env->Top(5).ToNumber(env));
                    st.BoundRB.x = GFC_PIXELS_TO_TWIPS((Float)env->Top(4).ToNumber(env));
                    st.BoundRB.y = GFC_PIXELS_TO_TWIPS((Float)env->Top(3).ToNumber(env));
                    env->Drop(4);
                }

                st.InitCenterDelta(lockCenter);

                env->Drop3();

                GFxMovieRoot *pmovieRoot = env->GetTarget()->GetMovieRoot();
                GASSERT(pmovieRoot);

                if (pmovieRoot && st.pCharacter)
                    pmovieRoot->SetDragState(st);

                break;
            }

            case 0x28: {
                GFxMovieRoot *pmovieRoot = env->GetTarget()->GetMovieRoot();
                GASSERT(pmovieRoot);

                pmovieRoot->StopDrag();
                break;
            }

            case 0x29:
                env->Top1().SetBool(env->Top1().ToStringVersioned(env, version) <
                                    env->Top().ToStringVersioned(env, version));
                env->Drop1();
                break;

            case 0x2A:
                env->UnwindTryBlocks(pc, &tryBlocksCount);
                env->Exception = env->Top();
                env->Drop1();
                NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                break;

            case 0x2B: {
                const GASValue &objVal = env->Top();
                const GASValue &ctorFuncVal = env->Top1();
                GASValue rv(GASValue::NULLTYPE);

                if (ctorFuncVal.IsFunction())
                {
                    GASFunctionRef ctorFunc = ctorFuncVal.ToFunction(env);
                    if (!ctorFunc.IsNull())
                    {
                        GASObjectInterface *obj = objVal.ToObjectInterface(env);
                        if (obj != 0)
                        {
                            GASValue prototypeVal;
                            if (ctorFunc->GetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_prototype),
                                                       &prototypeVal))
                            {
                                GASObject *prototype = prototypeVal.ToObject(env);
                                if (obj->InstanceOf(env, prototype))
                                {
                                    rv.SetAsObjectInterface(obj);
                                }
                            }
                            else
                            {
                                if (verboseActionErrors)
                                    log.LogScriptError(
                                        "Error: The constructor function in 'cast' should have 'prototype'.\n");
                            }
                        }
                    }
                }
                else
                {
                    if (verboseActionErrors)
                        log.LogScriptError("Error: The parameter of 'cast' should be a function.\n");
                }

                env->Drop2();
                env->Push(rv);
                break;
            }

            case 0x2C: {
                GASValue ctorFuncVal(env->Top());
                int intfNum = env->Top1().ToInt32(env);
                env->Drop2();

                if (ctorFuncVal.IsFunction())
                {
                    GASFunctionRef ctorFunc = ctorFuncVal.ToFunction(env);
                    if (!ctorFunc.IsNull())
                    {
                        GASValue protoVal;
                        if (ctorFunc->GetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_prototype), &protoVal))
                        {
                            GASObject *proto = protoVal.ToObject(env);
                            if (proto != 0)
                            {
                                proto->AddInterface(env->GetSC(), intfNum, NULL);
                                for (int i = 0; i < intfNum; ++i)
                                {
                                    const GASValue &intfVal = env->Top(i);
                                    if (intfVal.IsFunction())
                                    {
                                        GASFunctionRef intfFunc = intfVal.ToFunction(env);
                                        if (!intfFunc.IsNull())
                                        {
                                            proto->AddInterface(env->GetSC(), i, intfFunc.GetObjectPtr());
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError(
                                    "Error: The constructor function in 'implements' should have 'prototype'.\n");
                        }
                    }
                }
                else
                {
                    if (verboseActionErrors)
                        log.LogScriptError("Error: The parameter of 'implements' should be a function.\n");
                }
                env->Drop(intfNum);
                break;
            }

            case 0x30: {
                int max = env->Top().ToInt32(env);
                if (max < 1)
                    max = 1;
                env->Top().SetInt(GAS_GetRandomNumber(env->GetMovieRoot()) % UInt(max));
                break;
            }

            case 0x31: {
                UInt strLen = env->Top().ToStringVersioned(env, version).GetLength();
                env->Top().SetInt(strLen);
                break;
            }

            case 0x32:
                env->Top().SetInt(env->Top().ToString(env).ToCStr()[0]);
                break;

            case 0x33: {
                char buf[2];
                buf[0] = (char)env->Top().ToInt32(env);
                buf[1] = 0;
                env->Top().SetString(env->CreateString(buf));
                break;
            }

            case 0x34:
                env->Push((GASNumber)env->GetTarget()->GetMovieRoot()->GetASTimerMs());
                break;

            case 0x35: {
                GASString retVal(GASStringProto::StringSubstring(env->Top(2).ToStringVersioned(env, version),
                                                                 env->Top1().ToInt32(env) - 1,
                                                                 env->Top().ToInt32(env)));
                env->Drop2();
                env->Top().SetString(retVal);
                break;
            }

            case 0x36: {
                GASString str(env->Top().ToStringVersioned(env, version));
                env->Top().SetInt((str.GetSize() == 0) ? 0 : str.GetCharAt(0));
                break;
            }

            case 0x37: {
                wchar_t buf[2];
                buf[0] = (wchar_t)env->Top().ToUInt32(env);
                buf[1] = 0;
                env->Top().SetString(env->CreateString(buf));
                break;
            }

            case 0x3A: {
                bool res = false;
                const GASValue &top1 = env->Top1();
                if (version <= 6 && (top1.IsNull() || top1.IsUndefined()))
                {
                    GASString propname = env->Top().ToString(env);
                    GASValue owner;
                    if (env->FindOwnerOfMember(propname, &owner, &WithStack))
                    {
                        GASObjectInterface *pobj = owner.ToObjectInterface(env);
                        if (pobj)
                            res = pobj->DeleteMember(env->GetSC(), propname);
                    }
                }
                else
                {
                    GASObjectInterface *pobj = env->Top1().ToObjectInterface(env);
                    if (pobj)
                    {
                        res = pobj->DeleteMember(env->GetSC(), env->Top().ToString(env));
                    }
                }
                env->Drop1();
                env->Top().SetBool(res);
                break;
            }

            case 0x3B: {
                GASString memberName(env->Top().ToString(env));
                GASValue ownerVal;
                GASObjectInterface *piobj = NULL;

                bool found = false;
                if (memberName.IsNotPath() || !GASEnvironment::IsPath(memberName))
                {
                    found = env->FindOwnerOfMember(memberName, &ownerVal, &WithStack);
                }
                else
                {
                    bool retVal = env->FindVariable(memberName, NULL, &WithStack, NULL, &ownerVal, false, &memberName);
                    found = (retVal && !ownerVal.IsUndefined());
                }

                if (found)
                {
                    piobj = ownerVal.ToObjectInterface(env);
                    if (piobj)
                    {
                        env->Top().SetBool(piobj->DeleteMember(env->GetSC(), memberName));
                    }
                }
                if (!piobj)
                {
                    env->Top().SetBool(false);
                }
                break;
            }

            case 0x3C: {
                GASString varname = env->Top1().ToString(env);
                if (isFunc2 || (execType == Exec_Function))
                    env->SetLocal(varname, env->Top());
                else
                    env->SetVariable(varname, env->Top(), &WithStack);
                env->Drop2();
                break;
            }

            case 0x3D: {
                GASValue function;
                GASValue owner;
                bool invokeFunction = true;

                if (env->Top().GetType() == GASValue::STRING)
                {
                    const GASString functionName(env->Top().ToString(env));
                    env->GetVariable(functionName, &function, &WithStack, 0, &owner);

                    if (!function.IsFunction())
                    {
                        GPtr<GASObject> obj;
                        if (function.IsObject() && (obj = function.ToObject(env)) && obj->IsSuper())
                        {
                            function = obj->Get__constructor__(env->GetSC());
                            owner.SetAsObject(obj);
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError("Error: CallFunction - '%s' is not a function\n",
                                                   functionName.ToCStr());
                            invokeFunction = false;
                        }
                    }
                }
                else
                {
                    function = env->Top();
                }

                int nargs = (int)env->Top1().ToNumber(env);
                GASValue result;
                if (invokeFunction)
                {
                    GASObjectInterface *ownerObj = owner.ToObjectInterface(env);
                    GAS_Invoke(function, &result, ownerObj, env, nargs, env->GetTopIndex() - 2, 0);
                }
                env->Drop(nargs + 1);
                env->Top() = result;

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x3E: {
                if (retval)
                {
                    *retval = env->Top();
                }
                env->Drop1();

                NextPc = StopPc;
                break;
            }

            case 0x3F: {
                GASNumber result = 0;
                GASNumber y = env->Top().ToNumber(env);
                GASNumber x = env->Top1().ToNumber(env);
                if (y != 0)
                {
                    result = (GASNumber)fmod(x, y);
                }
                env->Drop2();
                env->Push(result);
                break;
            }

            case 0x40: {
                GASString classname(env->Top().ToString(env));
                int nargs = (int)env->Top1().ToNumber(env);
                env->Drop2();

                if (verboseAction)
                    log.LogAction("---new object: %s\n", classname.ToCStr());

                GPtr<GASObject> pnewObj;
                GASValue constructor;

                if (env->GetVariable(classname, &constructor, &WithStack) && constructor.IsFunction())
                {
                    GASFunctionRef func = constructor.ToFunction(env);
                    pnewObj = *env->OperatorNew(func, nargs);

                    if (!pnewObj)
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: can't create object with unknown class '%s'\n",
                                               classname.ToCStr());
                    }
                }
                else
                {
                    if (verboseActionErrors)
                        log.LogScriptError("Error: can't create object with unknown class '%s'\n", classname.ToCStr());
                }

                env->Drop(nargs);
                if (pnewObj)
                    env->Push(pnewObj.GetRawRef());
                else
                    env->Push(GASValue());

                if (verboseAction)
                    log.LogAction("New object %s at %p\n", classname.ToCStr(), pnewObj.GetPtr());

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x41: {
                GASString varname = env->Top().ToString(env);
                if (isFunc2 || (execType == Exec_Function))
                    env->DeclareLocal(varname);
                env->Drop1();
                break;
            }

            case 0x42: {
                int arraySize = (int)env->Top().ToNumber(env);
                env->Drop1();

                GASValue result;
                GASArrayProto::GlobalCtor(GASFnCall(&result, 0, env, arraySize, env->GetTopIndex()));

                if (arraySize > 0)
                    env->Drop(arraySize);
                env->Push(result);
                break;
            }

            case 0x43: {
                int argCount = (int)env->Top().ToNumber(env);
                GPtr<GASObject> pobj = *env->OperatorNewRaw(env->GetBuiltin(GASBuiltin_Object));
                env->Drop1();

                if (pobj)
                {
                    for (int i = 0; i < argCount; i++)
                    {
                        if (env->GetTopIndex() >= 1)
                        {
                            if (env->Top1().GetType() == GASValue::STRING)
                                pobj->SetMember(env, env->Top1(), env->Top());
                            env->Drop2();
                        }
                    }
                }
                env->Push(pobj.GetPtr());

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x44: {
                GASBuiltinType typeStrIndex = GASBuiltin_undefined;
                const GASValue &top = env->Top();

                switch (top.GetType())
                {
                case GASValue::UNDEFINED:
                    break;
                case GASValue::STRING:
                    typeStrIndex = GASBuiltin_string;
                    break;
                case GASValue::BOOLEAN:
                    typeStrIndex = GASBuiltin_boolean;
                    break;
                case GASValue::CHARACTER: {
                    GFxASCharacter *pchar = env->Top().ToASCharacter(env);
                    if (!pchar || (pchar && pchar->IsSprite()))
                        typeStrIndex = GASBuiltin_movieclip;
                    else
                        typeStrIndex = GASBuiltin_object;
                    break;
                }
                case GASValue::OBJECT:
                    typeStrIndex = GASBuiltin_object;
                    break;
                case GASValue::NULLTYPE:
                    typeStrIndex = GASBuiltin_null;
                    break;
                case GASValue::FUNCTION:
                    typeStrIndex = GASBuiltin_function;
                    break;
                default:
                    if (top.IsNumber())
                        typeStrIndex = GASBuiltin_number;
                    else
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: typeof unknown: %02X\n", env->Top().GetType());
                    }
                    break;
                }

                env->Top().SetString(env->GetBuiltin(typeStrIndex));
                break;
            }

            case 0x45: {
                GFxASCharacter *pchar = env->Top().ToASCharacter(env);
                if (pchar)
                    env->Top().SetString(pchar->GetCharacterHandle()->GetNamePath());
                else
                    env->Top().SetUndefined();
                break;
            }

            case 0x55:
            case 0x46: {
                GASObjectInterface *piobj = 0;
                GASValue varName = env->Top();
                env->Drop1();

                GASValue nullvalue;
                nullvalue.SetNull();
                env->Push(nullvalue);

                if (actionId == 0x55)
                {
                    piobj = varName.ToObjectInterface(env);
                    if (!piobj)
                        break;
                }
                else
                {
                    GASString varString(varName.ToString(env));
                    GASValue variable;
                    if (env->GetVariable(varString, &variable, &WithStack))
                    {
                        piobj = variable.ToObjectInterface(env);
                        if (!piobj)
                            break;
                    }
                    else
                        break;
                }

                if (verboseAction)
                    log.LogAction("---enumerate - Push: NULL\n");

                struct EnumerateOpVisitor : public GASObjectInterface::MemberVisitor
                {
                    GASEnvironment *pEnv;
                    GFxActionLogger *pLog;

                    // FUNCTION: 0x00930C30
                    EnumerateOpVisitor(GASEnvironment *penv, GFxActionLogger *plog)
                    {
                        pEnv = penv;
                        pLog = plog;
                    }

                    // FUNCTION: 0x00938260
                    virtual void Visit(const GASString &name, const GASValue &, UByte)
                    {
                        pEnv->Push(name);
                        if (pLog)
                            pLog->LogAction("---enumerate - Push: %s\n", name.ToCStr());
                    }
                };

                EnumerateOpVisitor memberVisitor(env, &log);
                piobj->VisitMembers(env->GetSC(), &memberVisitor,
                                    GASObjectInterface::VisitMember_Prototype |
                                        GASObjectInterface::VisitMember_ChildClips);
                break;
            }

            case 0x47:
                env->Top1().Add(env, env->Top());
                env->Drop1();
                break;

            case 0x48:
                env->Top1() = env->Top1().Compare(env, env->Top(), -1);
                env->Drop1();
                break;

            case 0x49:
                env->Top1().SetBool(env->Top1().IsEqual(env, env->Top()));
                env->Drop1();
                break;

            case 0x4A:
                env->Top().ConvertToNumber(env);
                break;

            case 0x4B:
                env->Top().ConvertToStringVersioned(env, version);
                break;

            case 0x4C:
                env->Push(env->Top());
                break;

            case 0x4D: {
                GASValue temp = env->Top1();
                env->Top1() = env->Top();
                env->Top() = temp;
                break;
            }

            case 0x4E: {
                GASValue &top1Ref = env->Top1();
                GASObjectInterface *pobj = top1Ref.ToObjectInterface(env);

                if (!pobj)
                {
                    GASValue objVal = env->PrimitiveToTempObject(1);
                    if ((pobj = objVal.ToObject(env)) != 0)
                    {
                        if (!env->GetMember(pobj, env->Top(), &top1Ref))
                        {
                            top1Ref.SetUndefined();
                        }
                    }
                    else
                    {
                        top1Ref.SetUndefined();
                    }
                }
                else
                {
                    GPtr<GASObject> pobjSave;
                    if (top1Ref.IsObject() || top1Ref.IsFunction())
                        pobjSave = top1Ref.ToObject(env);

                    top1Ref.SetUndefined();
                    env->GetMember(pobj, env->Top(), &top1Ref);

                    if (verboseAction)
                    {
                        GASString s1(top1Ref.ToDebugString(env));
                        if (top1Ref.ToObjectInterface(env) == NULL)
                        {
                            GASString s0(env->Top().ToString(env));
                            log.LogAction("-- GetMember %s=%s\n", s0.ToCStr(), s1.ToCStr());
                        }
                        else
                        {
                            GASString s0(env->Top().ToString(env));
                            log.LogAction("-- GetMember %s=%s at %p\n", s0.ToCStr(), s1.ToCStr(),
                                          top1Ref.ToObjectInterface(env));
                        }
                    }
                }

                env->Drop1();

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x4F: {
                GASObjectInterface *piobj = env->Top(2).ToObjectInterface(env);
                if (piobj)
                {
                    piobj->SetMember(env, env->Top1(), env->Top());

                    if (verboseAction)
                    {
                        GASString s2(env->Top(2).ToDebugString(env));
                        GASString s0(env->Top().ToDebugString(env));
                        GASString s1(env->Top1().ToString(env));

                        log.LogAction("-- SetMember %s.%s=%s\n", s2.ToCStr(), s1.ToCStr(), s0.ToCStr());
                    }
                }
                else
                {
                    if (verboseAction)
                    {
                        GASString s2(env->Top(2).ToDebugString(env));
                        GASString s1(env->Top1().ToDebugString(env));
                        GASString s0(env->Top().ToDebugString(env));

                        log.LogAction("- SetMember %s.%s=%s on invalid object\n", s2.ToCStr(), s1.ToCStr(),
                                      s0.ToCStr());
                    }
                }
                env->Drop3();

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x50:
                env->Top().Add(env, 1);
                break;

            case 0x51:
                env->Top().Sub(env, 1);
                break;

            case 0x52: {
                int nargs = (int)env->Top(2).ToNumber(env);
                GASValue result;

                GASString methodName(env->Top().ToString(env));
                GASObjectInterface *piobj = 0;

                if (env->Top().IsUndefined() || methodName.IsEmpty())
                {
                    GASValue function = env->Top1();

                    GPtr<GASObject> obj;
                    GASValue thisVal;

                    if (function.IsObject() && (obj = function.ToObject(env)) && obj->IsSuper())
                    {
                        function = obj->Get__constructor__(env->GetSC());
                        thisVal.SetAsObject(obj);
                    }
                    else
                    {
                        env->GetVariable(env->GetBuiltin(GASBuiltin_this), &thisVal, &WithStack);
                    }

                    if (function.IsFunction())
                    {
                        GAS_Invoke(function, &result, thisVal, env, nargs, env->GetTopIndex() - 3, 0);
                    }
                    else
                    {
                        if (verboseActionErrors)
                            log.LogScriptError(
                                "Error: CallMethod \"as a function\" - pushed object is not a function object\n");
                    }
                }
                else if (!env->Top1().IsFunction() && (piobj = env->Top1().ToObjectInterface(env)) != 0)
                {
                    GASValue method;

                    if (piobj->IsSuper())
                    {
                        GPtr<GASSuperObject> superObj = static_cast<GASSuperObject *>(piobj);
                        GPtr<GASObject> newProto = superObj->GetSuperProto()->FindOwner(env->GetSC(), methodName);
                        if (newProto)
                        {
                            superObj->SetAltProto(newProto);
                        }
                        else
                            piobj = 0;
                    }

                    if (piobj)
                    {
                        if (env->GetMember(piobj, methodName, &method))
                        {
                            if (!method.IsFunction())
                            {
                                if (verboseActionErrors)
                                    log.LogScriptError("Error: CallMethod - '%s' is not a method\n",
                                                       methodName.ToCStr());
                            }
                            else
                            {
                                GAS_Invoke(method, &result, piobj, env, nargs, env->GetTopIndex() - 3,
                                           methodName.ToCStr());
                            }
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError("Error: CallMethod - can't find method %s\n", methodName.ToCStr());
                        }
                    }
                }
                else if (env->Top1().IsFunction())
                {
                    const GASValue &thisVal = env->Top1();
                    piobj = thisVal.ToObject(env);
                    if (piobj != 0)
                    {
                        GASValue method;
                        if (env->GetMember(piobj, methodName, &method))
                        {
                            GAS_Invoke(method, &result, thisVal, env, nargs, env->GetTopIndex() - 3,
                                       methodName.ToCStr());
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError("Error: Static method '%s' is not found.\n", methodName.ToCStr());
                        }
                    }
                    else
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: Function is not an object for static method '%s'.\n",
                                               methodName.ToCStr());
                    }
                }
                else
                {
                    GASValue objVal = env->PrimitiveToTempObject(1);
                    if (objVal.IsObject())
                    {
                        piobj = objVal.ToObject(env);
                        GASValue method;
                        if (env->GetMember(piobj, methodName, &method))
                        {
                            if (method.GetType() != GASValue::FUNCTION)
                            {
                                if (verboseActionErrors)
                                    log.LogScriptError("Error: CallMethod - '%s' is not a method\n",
                                                       methodName.ToCStr());
                            }
                            else
                            {
                                GAS_Invoke(method, &result, piobj, env, nargs, env->GetTopIndex() - 3,
                                           methodName.ToCStr());
                            }
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError("Error: CallMethod - can't find method %s\n", methodName.ToCStr());
                        }
                    }
                    else
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: CallMethod - '%s' on invalid object.\n", methodName.ToCStr());
                    }
                }
                env->Drop(nargs + 2);
                env->Top() = result;

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x53: {
                GASValue constructorName(env->Top());
                GASValue object(env->Top1());
                int nargs = (int)env->Top(2).ToNumber(env);
                env->Drop3();

                GASValue constructor;
                GASString constructorNameStr(constructorName.ToString(env));

                if (verboseAction)
                    log.LogAction("---new method: %s\n", constructorNameStr.ToCStr());

                if (constructorName.IsUndefined() || (constructorName.IsString() && constructorNameStr.IsEmpty()))
                {
                    constructor = object.ToFunction(env);
                }
                else
                {
                    GASObjectInterface *piobj = object.ToObjectInterface(env);
                    if (!piobj || !env->GetMember(piobj, constructorNameStr, &constructor))
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: Method '%s' is not found.\n", constructorNameStr.ToCStr());
                    }
                }

                GPtr<GASObject> pnewObj;
                if (constructor.IsFunction())
                {
                    GASFunctionRef func = constructor.ToFunction(env);
                    pnewObj = *env->OperatorNew(func, nargs);
                }
                else
                {
                    if (verboseActionErrors)
                        log.LogScriptError("Error: can't create object with unknown ctor\n");
                }

                env->Drop(nargs);
                env->Push(GASValue(pnewObj));
                if (verboseAction)
                    log.LogAction("New object created at %p\n", pnewObj.GetPtr());

                if (env->Exception.IsSet())
                {
                    env->UnwindTryBlocks(pc, &tryBlocksCount);
                    NextPc = env->CheckExceptions(this, NextPc, &tryBlocksCount, retval, WithStack, execType);
                }
                break;
            }

            case 0x54: {
                const GASValue &ctorFuncVal = env->Top();
                const GASValue &objVal = env->Top1();
                bool rv = false;

                if (ctorFuncVal.IsFunction())
                {
                    GASFunctionRef ctorFunc = ctorFuncVal.ToFunction(env);
                    if (!ctorFunc.IsNull())
                    {
                        GASObjectInterface *obj = objVal.ToObjectInterface(env);
                        if (obj != 0)
                        {
                            GASValue prototypeVal;
                            if (ctorFunc->GetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_prototype),
                                                       &prototypeVal))
                            {
                                GASObject *prototype = prototypeVal.ToObject(env);
                                rv = obj->InstanceOf(env, prototype);
                            }
                            else
                            {
                                if (verboseActionErrors)
                                    log.LogScriptError(
                                        "Error: The constructor function in InstanceOf should have 'prototype'.\n");
                            }
                        }
                    }
                }
                else
                {
                    if (verboseActionErrors)
                        log.LogScriptError("Error: The parameter of InstanceOf should be a function.\n");
                }

                env->Drop2();
                env->Push(rv);
                break;
            }

            case 0x60:
                env->Top1().And(env, env->Top());
                env->Drop1();
                break;
            case 0x61:
                env->Top1().Or(env, env->Top());
                env->Drop1();
                break;
            case 0x62:
                env->Top1().Xor(env, env->Top());
                env->Drop1();
                break;
            case 0x63:
                env->Top1().Shl(env, env->Top());
                env->Drop1();
                break;
            case 0x64:
                env->Top1().Asr(env, env->Top());
                env->Drop1();
                break;
            case 0x65:
                env->Top1().Lsr(env, env->Top());
                env->Drop1();
                break;
            case 0x66:
                if (!env->Top1().TypesMatch(env->Top()))
                {
                    env->Top1().SetBool(false);
                    env->Drop1();
                }
                else
                {
                    env->Top1().SetBool(env->Top1().IsEqual(env, env->Top()));
                    env->Drop1();
                }
                break;
            case 0x67:
                env->Top1() = env->Top1().Compare(env, env->Top(), 1);
                env->Drop1();
                break;
            case 0x68:
                env->Top1().SetBool(env->Top1().ToStringVersioned(env, version) >
                                    env->Top().ToStringVersioned(env, version));
                env->Drop1();
                break;

            case 0x69: {
                GASValue superClassCtorVal = env->Top();
                GASValue subClassCtorVal = env->Top1();
                GASFunctionRef superClassCtor = superClassCtorVal.ToFunction(env);
                GASFunctionRef subClassCtor = subClassCtorVal.ToFunction(env);
                if (!superClassCtor.IsNull() && !subClassCtor.IsNull())
                {
                    GASValue superProtoVal;
                    if (!superClassCtor->GetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_prototype),
                                                      &superProtoVal) ||
                        !superProtoVal.IsObject())
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: can't extends by the class w/o prototype.\n");
                    }
                    else
                    {
                        GPtr<GASObject> superProto = superProtoVal.ToObject(env);
                        GPtr<GASObject> newSubclassProto = *new GASObjectProto(env->GetSC(), superProto);

                        subClassCtor->SetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_prototype),
                                                   GASValue(newSubclassProto));
                        newSubclassProto->Set__constructor__(env->GetSC(), superClassCtor);
                    }
                }
                else
                {
                    if (superClassCtor.IsNull())
                        if (verboseActionErrors)
                            log.LogScriptError("Error: can't extends with unknown super class.\n");
                }

                env->Drop2();
                break;
            }
            }
        }
        else
        {
            if (verboseAction)
                log.LogAction("EX: %4.4X\t", pc);
            log.LogDisasm(&Buffer[pc]);

            int length = Buffer[pc + 1] | (Buffer[pc + 2] << 8);
            NextPc = pc + length + 3;

            switch (actionId)
            {
            default:
                break;

            case 0x81: {
                int frame = Buffer[pc + 3] | (Buffer[pc + 4] << 8);
                if (env->IsTargetValid())
                {
                    if (env->GetTarget())
                        env->GetTarget()->GotoFrame(frame);
                }
                break;
            }

            case 0x83: {
                const char *url = (const char *)&Buffer[pc + 3];
                UInt urlLen = (UInt)strlen(url);
                const char *target = (const char *)&Buffer[pc + 3 + urlLen + 1];

                if (verboseAction)
                    log.LogAction("GetURL - path: %s  URL: %s", target, url);

                if (strncmp(url, "FSCommand:", 10) == 0)
                {
                    GFxFSCommandHandler *phandler = poriginalTarget->GetMovieRoot()->pFSCommandHandler;
                    if (phandler)
                        phandler->Callback(env->GetTarget()->GetMovieRoot(), url + 10, target);
                }
                else
                {
                    env->GetMovieRoot()->AddLoadQueueEntry(target, url, env);
                }
                break;
            }

            case 0x87: {
                int reg = Buffer[pc + 3];
                if (isFunc2)
                {
                    *env->LocalRegisterPtr(reg) = env->Top();

                    if (verboseAction)
                    {
                        GASString vstr = env->Top().ToDebugString(env);
                        log.LogAction("-------------- local register[%d] = '%s'", reg, vstr.ToCStr());
                        GASObjectInterface *piobj = env->Top().ToObjectInterface(env);
                        if (piobj)
                            log.LogAction(" at %p", piobj);
                        log.LogAction("\n");
                    }
                }
                else if (reg >= 0 && reg < 4)
                {
                    env->GetGlobalRegister(reg) = env->Top();
                    if (verboseAction)
                    {
                        GASString vstr = env->Top().ToDebugString(env);
                        log.LogAction("-------------- global register[%d] = '%s'", reg, vstr.ToCStr());
                        GASObjectInterface *piobj = env->Top().ToObjectInterface(env);
                        if (piobj)
                            log.LogAction(" at %p", piobj);
                        log.LogAction("\n");
                    }
                }
                else if (verboseActionErrors)
                {
                    log.LogScriptError("Error: StoreRegister[%d] - register out of bounds!", reg);
                }
                break;
            }

            case 0x88:
                ProcessDeclDict(env->GetSC(), pc, NextPc, log);
                break;

            case 0x8A:
            case 0x8D: {
                UInt frame = 0;
                GFxSprite *ptargetSprite = env->IsTargetValid() ? env->GetTarget()->ToSprite() : 0;
                UInt skip = 0;
                bool result;
                if (actionId == 0x8A)
                {
                    frame = Buffer[pc + 3] | (Buffer[pc + 4] << 8);
                    skip = Buffer[pc + 5];
                    result = true;
                }
                else
                {
                    result = ResolveFrameNumber(env, env->Top(), 0, &frame);
                    skip = Buffer[pc + 3];
                    env->Drop1();
                }

                if (ptargetSprite && result)
                {
                    UInt frameCount = ptargetSprite->GetFrameCount();
                    if (frameCount > 0 && frame >= frameCount)
                        frame = frameCount - 1;
                    if (frame >= ptargetSprite->GetLoadingFrame())
                    {
                        UInt len = GetLength();
                        UInt curpc = (UInt)NextPc;
                        for (UInt i = 0; i < skip && curpc < len; ++i)
                        {
                            UByte cmd = Buffer[curpc++];
                            if (cmd & 0x80)
                            {
                                curpc += (Buffer[curpc] | (Buffer[curpc + 1] << 8));
                                curpc += 2;
                            }
                        }
                        if (curpc >= len)
                        {
                            if (verboseActionErrors)
                                log.LogScriptError(
                                    "Error: WaitForFrame branch to offset %d - this section only runs to %d\n", NextPc,
                                    StopPc);
                        }
                        else
                        {
                            NextPc = (int)curpc;
                        }
                    }
                }
                break;
            }

            case 0x8B: {
                const char *ptargetName = (const char *)&Buffer[pc + 3];
                if (ptargetName[0] == 0)
                {
                    env->SetTarget(poriginalTarget);
                }
                else
                {
                    GASString targetName(env->CreateString(ptargetName));
                    GFxASCharacter *ptarget = env->FindTarget(targetName);
                    if (!ptarget)
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: SetTarget(tellTarget) with invalid target '%s'.\n", ptargetName);
                        env->SetInvalidTarget(poriginalTarget);
                    }
                    else
                    {
                        env->SetTarget(ptarget);
                    }
                }
                break;
            }

            case 0x8C: {
                const char *frameLabel = (const char *)&Buffer[pc + 3];
                if (env->IsTargetValid())
                {
                    GFxASCharacter *ptarget = env->GetTarget();
                    GASSERT(ptarget);
                    GFxSprite *ptargetSprite = ptarget->ToSprite();
                    if (ptargetSprite)
                        ptargetSprite->GotoLabeledFrame(frameLabel);
                }
                break;
            }

            case 0x8E: {
                GPtr<GASAsFunctionObject> func =
                    *new GASAsFunctionObject(env, this, NextPc, 0, WithStack, Exec_Function2);

                int i = pc;
                i += 3;

                GASString name = env->CreateString((const char *)&Buffer[i]);
                i += (int)name.GetSize() + 1;

                int nargs = Buffer[i] | (Buffer[i + 1] << 8);
                i += 2;

                UByte registerCount = Buffer[i];
                i += 1;
                func->SetLocalRegisterCount(registerCount);

                UInt16 flags = Buffer[i] | (Buffer[i + 1] << 8);
                i += 2;
                func->SetFunction2Flags(flags);

                for (int n = 0; n < nargs; n++)
                {
                    int argReg = Buffer[i];
                    ++i;

                    const char *pargStr = (const char *)&Buffer[i];
                    UPInt argLen = strlen(pargStr);
                    i += (int)func->AddArg(argReg, env->CreateString(pargStr, argLen)).Name.GetSize() + 1;
                }

                int codeLength = Buffer[i] | (Buffer[i + 1] << 8);
                i += 2;

                NextPc += codeLength;
                func->SetLength(codeLength);

                GASFunctionRef funcRef = func.GetPtr();

                GASLocalFrame *localFrame = env->GetTopLocalFrame();
                if (localFrame)
                {
                    funcRef.SetLocalFrame(localFrame);
                    localFrame->LocallyDeclaredFuncs.set(func.GetPtr(), 0);
                }
                GASValue funcVal(funcRef);
                if (!name.IsEmpty())
                {
                    env->GetTarget()->SetMemberRaw(env->GetSC(), name, funcVal);
                }

                GASStringContext *psc = env->GetSC();
                GPtr<GASFunctionProto> funcProto =
                    *new GASFunctionProto(psc, env->GetPrototype(GASBuiltin_Object), funcRef, false);
                funcRef->SetProtoAndCtor(psc, env->GetPrototype(GASBuiltin_Function));
                func->SetMemberRaw(psc, env->GetBuiltin(GASBuiltin_prototype), GASValue(funcProto));

                if (name.IsEmpty())
                {
                    env->Push(funcVal);
                }

                break;
            }

            case 0x8F: {
                env->UnwindTryBlocks(pc, &tryBlocksCount);
                ++tryBlocksCount;
                GASUnknown_00934B50 tb;
                tb.pActionData = &Buffer[pc + 3];
                tb.StartPc = NextPc;
                tb.StackTop = env->Stack.TopIndex();
                env->PushTryBlock(tb);
                break;
            }

            case 0x94: {
                if (verboseAction)
                    log.LogAction("-------------- with block start: stack size is %d\n", (int)WithStack.size());
                if (WithStack.size() < 8)
                {
                    const GASValue &withObjVal = env->Top();
                    int blockLength = Buffer[pc + 3] | (Buffer[pc + 4] << 8);
                    int blockEnd = NextPc + blockLength;
                    if (withObjVal.IsCharacter())
                    {
                        GFxASCharacter *pch = env->Top().ToASCharacter(env);
                        WithStack.push_back(GASWithStackEntry(pch, blockEnd));
                    }
                    else
                    {
                        GASObject *pwithObj = env->Top().ToObject(env);
                        WithStack.push_back(GASWithStackEntry(pwithObj, blockEnd));
                    }
                }
                env->Drop1();
                break;
            }

            case 0x96: {
                int i = pc;
                do
                {
                    int type = Buffer[i + 3];
                    i++;
                    if (type == 4)
                    {
                        int reg = Buffer[i + 3];
                        i++;
                        if (isFunc2)
                        {
                            env->Push(*env->LocalRegisterPtr(reg));
                            if (verboseAction)
                            {
                                GASString vstr = env->Top().ToDebugString(env);
                                log.LogAction("-------------- pushed local register[%d] = '%s'", reg, vstr.ToCStr());
                                GASObjectInterface *piobj = env->Top().ToObjectInterface(env);
                                if (piobj)
                                    log.LogAction(" at %p", piobj);
                                log.LogAction("\n");
                            }
                        }
                        else if (reg >= 0 && reg < 4)
                        {
                            env->Push(env->GetGlobalRegister(reg));
                            if (verboseAction)
                            {
                                GASString vstr = env->Top().ToDebugString(env);
                                log.LogAction("-------------- pushed global register[%d] = '%s'", reg, vstr.ToCStr());
                                GASObjectInterface *piobj = env->Top().ToObjectInterface(env);
                                if (piobj)
                                    log.LogAction(" at %p", piobj);
                                log.LogAction("\n");
                            }
                        }
                        else
                        {
                            env->Push(GASValue());
                            if (verboseActionErrors)
                                log.LogScriptError("Error: push register[%d] - register out of bounds\n", reg);
                        }
                    }
                    else if (type == 8)
                    {
                        UInt id = Buffer[i + 3];
                        i++;
                        if (id < Dictionary.size())
                        {
                            env->Push(Dictionary[id]);
                            if (verboseAction)
                                log.LogAction("-------------- pushed '%s'\n", Dictionary[id].ToCStr());
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError("Error: DictLookup(%d) is out of bounds\n", id);
                            env->Push(GASValue());
                            if (verboseAction)
                                log.LogAction("-------------- pushed 0\n");
                        }
                    }
                    else if (type == 0)
                    {
                        const GASString str(env->CreateString((const char *)&Buffer[i + 3]));
                        i += (int)str.GetSize() + 1;
                        env->Push(str);

                        if (verboseAction)
                            log.LogAction("-------------- pushed '%s'\n", str.ToCStr());
                    }
                    else if (type == 1)
                    {
                        union {
                            float f;
                            UInt32 i;
                        } u;
                        memcpy(&u.i, &Buffer[i + 3], sizeof(UInt32));
                        i += 4;

                        env->Push(u.f);
                        if (verboseAction)
                            log.LogAction("-------------- pushed '%f'\n", u.f);
                    }
                    else if (type == 2)
                    {
                        GASValue nullvalue;
                        nullvalue.SetNull();
                        env->Push(nullvalue);
                        if (verboseAction)
                            log.LogAction("-------------- pushed NULL\n");
                    }
                    else if (type == 3)
                    {
                        env->Push(GASValue());

                        if (verboseAction)
                            log.LogAction("-------------- pushed UNDEFINED\n");
                    }
                    else if (type == 5)
                    {
                        bool boolVal = Buffer[i + 3] ? true : false;
                        i++;
                        env->Push(boolVal);

                        if (verboseAction)
                            log.LogAction("-------------- pushed %s\n", boolVal ? "true" : "false");
                    }
                    else if (type == 6)
                    {
                        union {
                            double D;
                            UInt64 I;
                            struct
                            {
                                UInt32 Lo;
                                UInt32 Hi;
                            } Sub;
                        } u;
                        memcpy(&u.Sub.Hi, &Buffer[i + 3], sizeof(UInt32));
                        memcpy(&u.Sub.Lo, &Buffer[i + 3 + sizeof(UInt32)], sizeof(UInt32));
                        i += 8;

                        env->Push(u.D);
                        if (verboseAction)
                            log.LogAction("-------------- pushed double %f\n", u.D);
                    }
                    else if (type == 7)
                    {
                        SInt32 val = (Buffer[i + 3]) | (Buffer[i + 3 + 1] << 8) | (Buffer[i + 3 + 2] << 16) |
                                     (Buffer[i + 3 + 3] << 24);
                        i += 4;

                        env->Push(val);
                        if (verboseAction)
                            log.LogAction("-------------- pushed int32 %d\n", val);
                    }
                    else if (type == 9)
                    {
                        UInt id = Buffer[i + 3] | (Buffer[i + 4] << 8);
                        i += 2;
                        if (id < Dictionary.size())
                        {
                            env->Push(Dictionary[id]);

                            if (verboseAction)
                                log.LogAction("-------------- pushed '%s'\n", Dictionary[id].ToCStr());
                        }
                        else
                        {
                            if (verboseActionErrors)
                                log.LogScriptError("Error: DictLookup(%d) is out of bounds\n", id);

                            env->Push(GASValue());
                            if (verboseAction)
                                log.LogAction("-------------- pushed 0");
                        }
                    }
                } while (i - pc < length);

                break;
            }

            case 0x99: {
                SInt16 offset = (Buffer[pc + 3]) | (Buffer[pc + 4] << 8);
                NextPc += offset;
                if ((UInt)NextPc >= GetLength())
                {
                    env->SetTarget(poriginalTarget);
                    if (verboseActionErrors)
                        log.LogScriptError(" Error: Branch destination %d is out of action buffer bounds!\n", NextPc);
                    return;
                }
                break;
            }

            case 0x9A: {
                UByte method = Buffer[pc + 3];
                GASString targetPath(env->Top().ToString(env));
                GASString url(env->Top1().ToString(env));

                if (verboseAction)
                    log.LogAction("GetURL2 - path: %s  URL: %s", targetPath.ToCStr(), url.ToCStr());

                if (strncmp(url.ToCStr(), "FSCommand:", 10) == 0)
                {
                    GFxFSCommandHandler *phandler = poriginalTarget->GetMovieRoot()->pFSCommandHandler;
                    if (phandler)
                        phandler->Callback(env->GetTarget()->GetMovieRoot(), url.ToCStr() + 10, targetPath.ToCStr());
                }
                else
                {
                    GFxLoadQueueEntry::LoadMethod loadMethod = GFxLoadQueueEntry::LM_None;
                    switch (method & 3)
                    {
                    case 1:
                        loadMethod = GFxLoadQueueEntry::LM_Get;
                        break;
                    case 2:
                        loadMethod = GFxLoadQueueEntry::LM_Post;
                        break;
                    }

                    const char *ptail = "";
                    int level =
                        GFxMovieRoot::ParseLevelName(targetPath.ToCStr(), &ptail, env->GetTarget()->IsCaseSensitive());

                    if (method & 0x80)
                    {
                        env->GetMovieRoot()->AddVarLoadQueueEntry(targetPath.ToCStr(), url.ToCStr(), loadMethod);
                    }
                    else if ((method & 0x40) || ((level != -1) && (*ptail == 0)))
                    {
                        env->GetMovieRoot()->AddLoadQueueEntry(targetPath.ToCStr(), url.ToCStr(), env, loadMethod);
                    }
                }

                env->Drop2();
                break;
            }

            case 0x9B: {
                GPtr<GASAsFunctionObject> func =
                    *new GASAsFunctionObject(env, this, NextPc, 0, WithStack, Exec_Function);

                int i = pc;
                i += 3;

                GASString name = env->CreateString((const char *)&Buffer[i]);
                i += (int)name.GetSize() + 1;

                int nargs = Buffer[i] | (Buffer[i + 1] << 8);
                i += 2;

                for (int n = 0; n < nargs; n++)
                {
                    i += (int)func->AddArg(0, env->CreateString((const char *)&Buffer[i])).Name.GetSize() + 1;
                }

                int codeLength = Buffer[i] | (Buffer[i + 1] << 8);
                i += 2;

                NextPc += codeLength;
                func->SetLength(codeLength);

                GASFunctionRef funcRef = func.GetPtr();

                GASLocalFrame *localFrame = env->GetTopLocalFrame();
                if (localFrame)
                {
                    funcRef.SetLocalFrame(localFrame);
                    localFrame->LocallyDeclaredFuncs.set(func.GetPtr(), 0);
                }
                GASValue funcVal(funcRef);
                if (!name.IsEmpty())
                {
                    env->GetTarget()->SetMemberRaw(env->GetSC(), name, funcVal);
                }

                GPtr<GASFunctionProto> funcProto =
                    *new GASFunctionProto(env->GetSC(), env->GetPrototype(GASBuiltin_Object), funcRef, false);
                funcRef->SetProtoAndCtor(env->GetSC(), env->GetPrototype(GASBuiltin_Function));
                func->SetMemberRaw(env->GetSC(), env->GetBuiltin(GASBuiltin_prototype), GASValue(funcProto));

                if (name.IsEmpty())
                {
                    env->Push(funcVal);
                }
                break;
            }

            case 0x9D: {
                SInt16 offset = Buffer[pc + 3] | (SInt16(Buffer[pc + 4]) << 8);
                bool test = env->Top().ToBool(env);
                env->Drop1();
                if (test)
                {
                    NextPc += offset;

                    if (NextPc > StopPc)
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: branch to offset %d - this section only runs to %d\n", NextPc,
                                               StopPc);
                    }
                }
                break;
            }

            case 0x9E: {
                GFxASCharacter *ptarget = env->GetTarget();
                if (env->IsTargetValid())
                {
                    UInt frameNumber = 0;
                    if (ResolveFrameNumber(env, env->Top(), &ptarget, &frameNumber))
                    {
                        GASSERT(ptarget);
                        GFxSprite *ptargetSprite = ptarget->ToSprite();
                        if (ptargetSprite)
                            ptargetSprite->CallFrameActions(frameNumber);
                    }
                    else
                    {
                        if (verboseActionErrors)
                            log.LogScriptError("Error: CallFrame('%s') - unknown frame\n",
                                               env->Top().ToString(env).ToCStr());
                    }
                    env->Drop1();
                }
                break;
            }

            case 0x9F: {
                UByte playFlag = Buffer[pc + 3];
                GFxMovie::PlayState state = (playFlag & 1) ? GFxMovie::Playing : GFxMovie::Stopped;
                int offset = 0;
                if (playFlag & 2)
                    offset = Buffer[pc + 4] | (Buffer[pc + 5] << 8);

                GFxASCharacter *ptarget = env->GetTarget();
                UInt frameNumber = 0;
                if (ResolveFrameNumber(env, env->Top(), &ptarget, &frameNumber))
                {
                    ptarget->GotoFrame(frameNumber + offset);
                    ptarget->SetPlayState(state);
                }
                env->Drop1();
                break;
            }
            }
        }
        pc = NextPc;
        if (verboseAction)
        {
            log.LogAction("==== stack top index %d ====\n", env->GetTopIndex());
        }
    }

    if (tryBlocksCount > 0)
    {
        int i = tryBlocksCount;
        do
        {
            GASUnknown_00934B50 tb = env->PopTryBlock();
            UInt topIdx = (UInt)env->GetTopIndex();
            if (topIdx > (UInt)tb.StackTop)
                env->Drop(topIdx - (UInt)tb.StackTop);

            const UByte *pdata = tb.pActionData;
            if (pdata[0] & 2)
            {
                int finallyPc = tb.StartPc;
                finallyPc += pdata[1] | (pdata[2] << 8);
                finallyPc += pdata[3] | (pdata[4] << 8);
                env->InFinally = 1;
                Execute(env, finallyPc, pdata[5] | (pdata[6] << 8), retval, WithStack, execType);
                env->InFinally = 0;
            }
        } while (--i > 0);
    }

    if (--env->ExecDepth == 0)
    {
        if (env->Exception.IsSet())
        {
            env->Exception.SetUnset();
            env->InFinally = 0;
        }
    }

    if (isOrigTargetValid)
        env->SetTarget(poriginalTarget);
    else
        env->SetInvalidTarget(poriginalTarget);

    if (verboseAction)
        log.LogAction("\n");
}

// FUNCTION: 0x00943160
void GASActionBuffer::Execute(GASEnvironment *penv)
{
    GTL::garray<GASWithStackEntry> withStack;
    Execute(penv, 0, (int)pBufferData->GetLength(), 0, withStack, ExecuteType(0));
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace
{
struct TryData
{
    const UByte *pData;
    __forceinline TryData(const UByte *p) : pData(p)
    {
    }
    __forceinline bool HasCatch() const
    {
        return (pData[0] & 1) != 0;
    }
    __forceinline bool HasFinally() const
    {
        return (pData[0] & 2) != 0;
    }
    __forceinline bool CatchInRegister() const
    {
        return (pData[0] & 4) != 0;
    }
    __forceinline UInt16 GetTrySize() const
    {
        return UInt16(pData[1] | (pData[2] << 8));
    }
    __forceinline UInt16 GetCatchSize() const
    {
        return UInt16(pData[3] | (pData[4] << 8));
    }
    __forceinline UInt16 GetFinallySize() const
    {
        return UInt16(pData[5] | (pData[6] << 8));
    }
    __forceinline UInt GetCatchRegister() const
    {
        return (HasCatch() && CatchInRegister()) ? UInt(pData[7]) : ~0u;
    }
};

} // namespace
static __forceinline void SetLocalReg(GASEnvironment *env, UInt reg, const GASValue &val)
{
    *env->LocalRegisterPtr(reg) = val;
}

static inline GASString GetCatchName(const TryData &td, GASEnvironment *penv)
{
    GASString name(penv->GetBuiltin(GASBuiltin_empty_));
    if (td.HasCatch() && !td.CatchInRegister())
        name = penv->CreateString((const char *)(td.pData + 7));
    return name;
}

// FUNCTION: 0x00942E40
int GASEnvironment::CheckExceptions(GASActionBuffer *pactionBuffer, int pc, int *ptryBlocksCount, GASValue *retval,
                                    const GTL::garray<GASWithStackEntry> &initialWithStack,
                                    GASActionBuffer::ExecuteType execType)
{
    bool caught;
    do
    {
        caught = false;
        if (!Exception.IsSet())
            return pc;

        int n = *ptryBlocksCount;
        while (n > 0 && !caught)
        {
            GASUnknown_00934B50 tb = PopTryBlock();
            --(*ptryBlocksCount);

            UInt topIdx = (UInt)GetTopIndex();
            if (topIdx > (UInt)tb.StackTop)
                Drop(topIdx - (UInt)tb.StackTop);

            TryData td((const UByte *)tb.pActionData);
            int tryStart;
            if (td.HasCatch())
            {
                UInt savedFrameTop = 0;
                GASValue *pexc;
                if (td.CatchInRegister())
                {
                    pexc = &Exception;
                    SetLocalReg(this, td.GetCatchRegister(), *pexc);
                }
                else
                {
                    savedFrameTop = GetLocalFrameTop();
                    GPtr<GASLocalFrame> prevFrame = GetTopLocalFrame(0);
                    GPtr<GASLocalFrame> newFrame = CreateNewLocalFrame();
                    newFrame->PrevFrame = prevFrame;
                    GASString varName(GetCatchName(td, this));
                    pexc = &Exception;
                    SetLocal(varName, *pexc);
                }
                pexc->SetUnset();
                tryStart = tb.StartPc;
                InFinally = 0;
                pactionBuffer->Execute(this, tryStart + td.GetTrySize(), td.GetCatchSize(), retval, initialWithStack,
                                       execType);
                caught = true;
                UInt finallySize = td.GetFinallySize();
                UInt trySize = UInt16(tb.pActionData[1] | (tb.pActionData[2] << 8));
                UInt catchSize = td.GetCatchSize();
                pc = finallySize + tryStart + trySize + catchSize;
                if (td.CatchInRegister())
                {
                    GASValue undefinedValue;
                    _ReadWriteBarrier();
                    *LocalRegisterPtr(td.GetCatchRegister()) = undefinedValue;
                }
                else
                {
                    SetLocalFrameTop(savedFrameTop);
                }
            }
            else
            {
                tryStart = tb.StartPc;
            }
            if (td.HasFinally())
            {
                UInt start = tryStart + td.GetTrySize() + td.GetCatchSize();
                InFinally = 1;
                pactionBuffer->Execute(this, start, td.GetFinallySize(), retval, initialWithStack, execType);
                InFinally = 0;
            }
            --n;
        }
    } while (caught);
    return (int)pactionBuffer->GetLength();
}

// FUNCTION: 0x0090B0D0 gfc_sprintf

// FUNCTION: 0x00934F30 std::ghash_set<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>,std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor>::node_hashf> >::add<std::ghash_node<GASString,GASFunctionRef,GASStringHashFunctor> >

// FUNCTION: 0x009362F0 std::garray_base<GASObjectInterface *,std::garray<GASObjectInterface *> >::clear
