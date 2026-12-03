// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>
#include "gfx/GFxLoaderImpl.h"

// From src/ThirdParty_Scaleform/0x00913500_FUN_00913500.cpp
// FUNCTION: 0x00913500 GFxURLBuilder::LocationInfo::~LocationInfo
#pragma inline_depth(1)
void EmitLocationInfoDestructor(GFxURLBuilder::LocationInfo &location)
{
    location.~LocationInfo();
}
#pragma inline_depth()

// Inserts an allocated node into the object's linked list under its lock.
// From src/ThirdParty_Scaleform/0x00913540_FUN_00913540.cpp
// FUNCTION: 0x00913540
void GFxLoaderImpl::RegisterLoadProcess(GFxLoaderTask *ptask)
{
    GLock::Locker lock(&LoadProcessesLock);
    GFxLoadProcessNode *pnode = new GFxLoadProcessNode(ptask);
    LoadProcesses.PushBack(pnode);
}
