// The original translation unit of the object 0x007C4BD0..0x007C4C30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CClientOptions.h"

extern CClientOptions *g_ClientOptions;

// FUNCTION: 0x007C4BD0
int CClientOptions::GetCorpseLimit()
{
    int iVar2 = 0;
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    switch (v)
    {
    case 0:
        iVar2 = 5;
        break;
    case 1:
        iVar2 = 10;
        break;
    case 2:
        iVar2 = 15;
        break;
    case 3:
        iVar2 = 20;
        break;
    }
    return iVar2;
}
