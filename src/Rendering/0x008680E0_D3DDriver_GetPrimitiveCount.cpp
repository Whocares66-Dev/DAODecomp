// Candidate for 0x008680E0 D3DDriver::GetPrimitiveCount.

#include "D3DDriver/D3DBatch.h"
namespace D3DDriver {
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);
int GetFormatDepthBits(int format);
}

// FUNCTION: 0x008680E0
unsigned D3DDriver::GetPrimitiveCount(unsigned count, unsigned primitiveType)
{
    switch (primitiveType) {
    case 4:
        return count / 3;
    case 5:
    case 6:
        return count - 2;
    case 2:
        return count >> 1;
    case 3:
        return count - 1;
    case 1:
        return count;
    default:
        return 0;
    }
}
