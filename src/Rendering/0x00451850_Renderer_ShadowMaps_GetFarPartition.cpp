namespace Renderer {
namespace ShadowMaps {

extern int s_farPartitionIndex;
extern int s_partitions;

// FUNCTION: 0x00451850
void* __cdecl GetFarPartition()
{
    if (s_farPartitionIndex != -1) {
        return (void*)(s_farPartitionIndex * 0x6d0 + s_partitions);
    }
    return 0;
}

}
}
