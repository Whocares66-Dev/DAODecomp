// Candidate for 0x0052CFD0 GraphicsStructures::SpeedTreeForest::GetWorldBoundingSphere. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Math/Sphere.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    bool GetWorldBoundingSphere(void* out);
    int pad0[0x110 / 4];
    Math::Sphere sphere;
};
}

// FUNCTION: 0x0052CFD0
bool GraphicsStructures::SpeedTreeForest::GetWorldBoundingSphere(void* out)
{
    static_cast<Math::Sphere*>(out)->operator=(this->sphere);
    return true;
}
