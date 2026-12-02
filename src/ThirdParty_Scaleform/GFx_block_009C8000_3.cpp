// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxColorTransform.h"
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxTimers.h"

// FUNCTION: 0x009C8A00
GASColorTransformObject::GASColorTransformObject(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_ColorTransform));
}

// FUNCTION: 0x009CBB80
GASObject *GASExternalInterfaceCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASExternalInterface(penv);
}

// FUNCTION: 0x009CBF60
GASIntervalTimer::GASIntervalTimer(GFxASCharacter *character, const GASString &methodName)
    : Character(character), MethodName(methodName), Interval(0), InvokeTime(0), Id(0), Active(true), Timeout(false)
{
}
