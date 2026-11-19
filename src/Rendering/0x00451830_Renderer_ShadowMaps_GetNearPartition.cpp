// Candidate for 0x00451830 Renderer::ShadowMaps::GetNearPartition.

namespace Renderer {
namespace ShadowMaps {

extern int s_nearPartitionIndex;
extern char* s_partitions;

// FUNCTION: 0x00451830
void* __cdecl GetNearPartition()
{
    if (s_nearPartitionIndex != -1) {
        return s_partitions + s_nearPartitionIndex * 0x6d0;
    }
    return 0;
}

}
}
