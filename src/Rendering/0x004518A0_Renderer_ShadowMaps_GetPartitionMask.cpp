namespace Renderer {
namespace ShadowMaps {

// FUNCTION: 0x004518A0
unsigned int __cdecl GetPartitionMask(int index)
{
    if (index != -1) {
        return 1u << index;
    }
    return 0xffffffff;
}

}
}
