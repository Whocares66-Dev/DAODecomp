#include "Renderer/FrameBufferEventGroup.h"  // verified class header (tools/adopt.py)
extern int g_graphicsDetailLevel;

namespace Renderer {



namespace ShadowMaps {

extern unsigned char s_flags;
extern char* s_partitions;

// FUNCTION: 0x004518E0
void __cdecl BlurPartition(int index)
{
    if (g_graphicsDetailLevel >= 2 && index == 0 && (s_flags & 3) != 0) {
        FrameBufferEventGroup* group = *(FrameBufferEventGroup**)(s_partitions + 0x6a8);
        group->RunOwnEvent();
    }
}

}
}
