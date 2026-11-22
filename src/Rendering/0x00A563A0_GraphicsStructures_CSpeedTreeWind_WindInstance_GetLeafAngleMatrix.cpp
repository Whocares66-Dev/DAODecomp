#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace ECBase {
template<class T> struct ECDynArray {
    static Math::Matrix4x4f s_default;
};
}

namespace GraphicsStructures {

class CSpeedTreeWind {
public:
    class WindInstance;
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[0x8C];
    unsigned int windMatrixCount;
    Math::Matrix4x4f* leafAngleMatrices;
    unsigned int leafAngleMatrixCount;
    void* GetLeafAngleMatrix(unsigned int index);
};
}

// FUNCTION: 0x00A563A0
void* GraphicsStructures::CSpeedTreeWind::WindInstance::GetLeafAngleMatrix(unsigned int index)
{
    Math::Matrix4x4f* result = 0;
    if (index < windMatrixCount) {
        if (index >= leafAngleMatrixCount) {
            return &ECBase::ECDynArray<Math::Matrix4x4f>::s_default;
        }
        result = leafAngleMatrices + index;
    }
    return result;
}
