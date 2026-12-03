// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"

// From src/ThirdParty_Scaleform/0x00935C50_FUN_00935C50.cpp
// FUNCTION: 0x00935C50 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GASLazyClassFactory>::container::find_index_core<GASString>(const GASString &,
                                                                                             size_t) const;

// Resolves and invokes a named method.
// From src/ThirdParty_Scaleform/0x0093DC70_FUN_0093DC70.cpp
// FUNCTION: 0x0093DC70
inline __declspec(noinline) bool GAS_InvokeParsed(const char *methodName, GASValue *result, GASObjectInterface *pthis,
                                                  GASEnvironment *penv, const char *methodArgFmt, va_list args)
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

// From src/ThirdParty_Scaleform/0x0093DDF0_FUN_0093DDF0.cpp
// FUNCTION: 0x0093DDF0
inline __declspec(noinline) bool GAS_Invoke(const char *methodName, GASValue *result, GASObjectInterface *pthis,
                                            GASEnvironment *penv, int numArgs, int firstArgBottomIndex)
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

extern bool (*const EmitGAS_InvokeParsed)(const char *, GASValue *, GASObjectInterface *, GASEnvironment *,
                                          const char *, va_list) = &GAS_InvokeParsed;
extern bool (*const EmitGAS_Invoke)(const char *, GASValue *, GASObjectInterface *, GASEnvironment *, int,
                                    int) = &GAS_Invoke;
