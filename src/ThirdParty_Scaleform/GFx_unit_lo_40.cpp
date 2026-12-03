// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// From src/ThirdParty_Scaleform/0x0097DB20_FUN_0097DB20.cpp
// FUNCTION: 0x0097DB20 GFxMovieRoot::GetDragState
extern void (GFxMovieRoot::*const EmitMovieRootGetDragState)(GFxMovieRoot::DragState *) = &GFxMovieRoot::GetDragState;
