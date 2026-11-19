#include <CNetLayer.h>

// FUNCTION: 0x00A338F0
int CNetLayer::vfunction35(unsigned int index)
{
    if (index < 4) {
        return *(int *)((char *)this + 0x28 + index * 0x950);
    }
    return 0;
}
