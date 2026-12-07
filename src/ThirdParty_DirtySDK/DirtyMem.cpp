// TOOLCHAIN: rtm
#include "DirtySDK/Net.h"
#include <windows.h>
#include "DirtyMem.h"

namespace DirtySDK
{
int g_memGroupDepth;

int g_memGroupStack[16] = {'dflt'};

// FUNCTION: 0x0044C230
void DirtyMemGroupEnter(int group)
{
    if (g_memGroupDepth < 0x10)
    {
        g_memGroupDepth = g_memGroupDepth + 1;
        g_memGroupStack[g_memGroupDepth] = group;
    }
}

// FUNCTION: 0x0044C250
void DirtyMemGroupLeave()
{
    if (g_memGroupDepth > 0)
    {
        --g_memGroupDepth;
    }
}

// FUNCTION: 0x0044C270
int DirtyMemGroupQuery()
{
    return g_memGroupStack[g_memGroupDepth];
}
} // namespace DirtySDK
