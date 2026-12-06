// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x00925520 GASPagedStack<GASValue>::PushPage
template void GASPagedStack<GASValue>::PushPage();

// FUNCTION: 0x00926290 GASPagedStack<GASValue>::PopPage
template void GASPagedStack<GASValue>::PopPage();

// FUNCTION: 0x00981420 GASPagedStack<GPtr<GASFunctionObject> >::PushPage
template void GASPagedStack<GPtr<GASFunctionObject>, 32>::PushPage();
