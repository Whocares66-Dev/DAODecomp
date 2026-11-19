extern bool g_shadowPartitionActive;

namespace Renderer {
namespace ShadowMaps {

extern int s_flags;
extern int s_currentPartitionIndex;
extern int s_activePartitionCount;
extern char* s_partitions;
extern float s_unusedArgument;

class Partition {
public:
    void FitProjection(float* params);
};

void __cdecl StartPartition(unsigned int index);

// FUNCTION: 0x00453440
void __cdecl StartPartition(unsigned int index)
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex == -1) {
        unsigned int uVar1 = (0u < index) ? index : 0u;
        unsigned int last = (unsigned int)(s_activePartitionCount - 1);
        s_currentPartitionIndex = (int)((uVar1 < last) ? uVar1 : last);
        ((Partition*)(s_partitions + s_currentPartitionIndex * 0x6d0))->FitProjection(&s_unusedArgument);
        s_flags = s_flags | 8;
        g_shadowPartitionActive = true;
    }
}

}
}
