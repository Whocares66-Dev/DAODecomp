// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
// GFxLoaderImpl's destructor on the SDK's class (gfx/GFxLoaderImpl.h). The game's destructor body is a separate
// function, 0x009135F0 (it abandons the pending load tasks: it gets the task manager, state 0x16, and walks the load
// process list under the lock). The SDK header has no such member, so it is called as the unnamed function it is
// and is not decompiled yet.
#include "../../include/GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"

void __fastcall FUN_009135F0(GFxLoaderImpl* loader);

// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl()
{
    FUN_009135F0(this);
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
