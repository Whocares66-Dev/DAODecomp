// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x00936D90 GASPagedStack::Pop
template void GASPagedStack<GPtr<GASFunctionObject> >::Pop(UInt);

// FUNCTION: 0x009385D0 GASPagedStack::Pop2
template void GASPagedStack<GASValue>::Pop2();
