// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// Executes an action buffer using a temporary with-stack and frees its buffer.
// From src/ThirdParty_Scaleform/0x00943160_FUN_00943160.cpp
// FUNCTION: 0x00943160
void GASActionBuffer::Execute(GASEnvironment *penv)
{
    GTL::garray<GASWithStackEntry> withStack;
    Execute(penv, 0, (int)pBufferData->GetLength(), 0, withStack, ExecuteType(0));
}
