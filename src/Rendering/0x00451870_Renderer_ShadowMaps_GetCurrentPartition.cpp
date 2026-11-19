namespace Renderer {
namespace ShadowMaps {

extern unsigned char s_flags;
extern int s_currentPartitionIndex;
extern char* s_partitions;

// FUNCTION: 0x00451870
void* __cdecl GetCurrentPartition(void)
{
    if ((s_flags & 3) != 0 && s_currentPartitionIndex != -1) {
        return s_partitions + s_currentPartitionIndex * 0x6d0;
    }
    return 0;
}

}
}
