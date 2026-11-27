// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// FUNCTION: 0x00925520 GASPagedStack<GASValue>::PushPage
template void GASPagedStack<GASValue>::PushPage();

// FUNCTION: 0x00926290 GASPagedStack<GASValue>::PopPage
template void GASPagedStack<GASValue>::PopPage();

// FUNCTION: 0x00936220 GASPagedStack<GPtr<GASFunctionObject> >::PopPage
template void GASPagedStack<GPtr<GASFunctionObject> >::PopPage();

// FUNCTION: 0x00936CD0 GASPagedStack<GASValue>::Pop
template void GASPagedStack<GASValue>::Pop(UInt);

// FUNCTION: 0x00936D90 GASPagedStack::Pop
template void GASPagedStack<GPtr<GASFunctionObject> >::Pop(UInt);

// FUNCTION: 0x009385D0 GASPagedStack::Pop2
template void GASPagedStack<GASValue>::Pop2();

// FUNCTION: 0x00938630 GASPagedStack<GASValue>::Pop3
template void GASPagedStack<GASValue>::Pop3();

// FUNCTION: 0x0096B4F0 GASPagedStack<GPtr<GASFunctionObject> >::GASPagedStack
template GASPagedStack<GPtr<GASFunctionObject>, 32>::GASPagedStack();

// FUNCTION: 0x0096BC60 GASPagedStack<GASValue>::~GASPagedStack
template GASPagedStack<GASValue, 32>::~GASPagedStack();

// FUNCTION: 0x00981420 GASPagedStack<GPtr<GASFunctionObject> >::PushPage
template void GASPagedStack<GPtr<GASFunctionObject>, 32>::PushPage();
