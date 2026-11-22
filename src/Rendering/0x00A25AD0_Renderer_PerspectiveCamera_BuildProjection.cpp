#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace Renderer {
class PerspectiveCamera {
public:
    int pad0[12];
    bool projectionDirty;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    int pad1[3];
    float projection[16];
    int pad2[(0x130 - 0x80) / 4];
    float nearDistance;
    float farDistance;
    int pad3[2];
    float fieldOfView;
    float aspectRatio;
    float GetAspectCorrection();
    void BuildProjection();
};
}

// FUNCTION: 0x00A25AD0
void Renderer::PerspectiveCamera::BuildProjection() {
    float ac = GetAspectCorrection();
    Math::Matrix4x4f::PerspectiveFovRH(projection, fieldOfView, aspectRatio * ac, nearDistance, farDistance);
    projectionDirty = false;
}
