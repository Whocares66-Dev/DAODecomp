// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxStringBuiltins.h"

// FUNCTION: 0x009B5D00
void GASStringBuiltinManager::ReleaseBuiltins()
{
    for (unsigned i = 0; i < GASBuiltinConst_Count_; ++i)
    {
        Builtins[i].pNode->Release();
        Builtins[i].pNode = 0;
    }
}

// FUNCTION: 0x009B5D30
GASStringBuiltinManager::GASStringBuiltinManager()
{
    InitBuiltins();
}

// FUNCTION: 0x009B5D50
GASStringBuiltinManager::~GASStringBuiltinManager()
{
    ReleaseBuiltins();
}
