// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x0096B440 GASPagedStack<GASValue,32>::GASPagedStack<GASValue,32>

// FUNCTION: 0x0096C750
GASEnvironment::GASEnvironment()
    : Target(0), IsInvalidTarget(false), pASLogger(NULL), Exception(GASValue::UNSET), ExecDepth(0), InFinally(0)
{
}

// FUNCTION: 0x0096C7F0
inline __declspec(noinline) GASEnvironment::~GASEnvironment()
{
}

void EmitGASEnvironmentScalarDtor(GASEnvironment *env)
{
    delete env;
}

// FUNCTION: 0x0096C8C0 GASEnvironment::`scalar deleting destructor'
