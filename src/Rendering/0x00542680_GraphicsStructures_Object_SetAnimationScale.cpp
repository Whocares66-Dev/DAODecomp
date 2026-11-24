#include "Math/Vector4f.h"
// Candidate for 0x00542680 GraphicsStructures::Object::SetAnimationScale. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


namespace GraphicsStructures {
class Object {
public:
    void SetAnimationScale(float scale);
private:
    int pad0[0x290 / 4];
    Math::Vector4f animationScale;
};
}

// FUNCTION: 0x00542680
void GraphicsStructures::Object::SetAnimationScale(float scale)
{
    animationScale.x = scale;
    animationScale.y = scale;
    animationScale.z = scale;
}
