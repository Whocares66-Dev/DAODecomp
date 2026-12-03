// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxASString.h"
#include "gfx/GFxLog.h"

// From src/ThirdParty_Scaleform/0x00980930_FUN_00980930.cpp
// FUNCTION: 0x00980930
GASStringManager::GASStringManager()
{
    pStringNodePages = 0;
    pFreeStringNodes = 0;
    pFreeTextBuffers = 0;
    pTextBufferPages = 0;

    EmptyStringNode.RefCount = 1;
    EmptyStringNode.Size = 0;
    EmptyStringNode.HashFlags = GASString::HashFunction("", 0) | GASString::Flag_ConstData | GASString::Flag_Builtin;
    EmptyStringNode.pData = "";
    EmptyStringNode.pManager = this;
    EmptyStringNode.pLower = &EmptyStringNode;

    StringSet.add(&EmptyStringNode);
}
