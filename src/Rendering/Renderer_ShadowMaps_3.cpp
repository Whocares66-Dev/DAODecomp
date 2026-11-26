
namespace Renderer {
namespace ShadowMaps {

extern unsigned int s_flags;

namespace Renderer {
namespace ShadowMaps {

// From src/Rendering/0x00451820_Renderer_ShadowMaps_IsEnabled.cpp
// FUNCTION: 0x00451820
bool __cdecl IsEnabled()
{
    unsigned char r = (unsigned char)((s_flags >> 1) & 1);
    return r;
}

}
}

// From src/Rendering/0x004518A0_Renderer_ShadowMaps_GetPartitionMask.cpp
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
