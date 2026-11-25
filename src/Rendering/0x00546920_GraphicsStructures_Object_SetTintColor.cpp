#include "GraphicsStructures/Object.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"

// FUNCTION: 0x00546920
void GraphicsStructures::Object::SetTintColor(void* src)
{
    __declspec(align(16)) Vector3 local30;
    Math::Vector4f local20;
    local30.CopyXYZ(src);
    // 0x004D4E90 is named on VectorUA4f by the address library (one folded body); the frame is 16-aligned and builds
    // no VectorUA4f, so the local is a Vector4f
    void* tint = reinterpret_cast<Math::VectorUA4f*>(&local20)->SetFromVector3W(&local30.x, tintColor.w);
    ApplyTintColor(tint);
}
