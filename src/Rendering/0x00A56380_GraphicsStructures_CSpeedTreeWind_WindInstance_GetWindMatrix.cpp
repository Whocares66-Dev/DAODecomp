#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[0x88];
    Math::Matrix4x4f* windMatrices;
    unsigned int windMatrixCount;
    void* GetWindMatrix(unsigned int index);
};
}

// FUNCTION: 0x00A56380
void* GraphicsStructures::CSpeedTreeWind::WindInstance::GetWindMatrix(unsigned int index)
{
    Math::Matrix4x4f* result = 0;
    if (index < windMatrixCount) {
        result = windMatrices + index;
    }
    return result;
}
