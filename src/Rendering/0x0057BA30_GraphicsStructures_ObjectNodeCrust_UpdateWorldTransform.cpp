#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Math/Matrix4x4f.h"

// FUNCTION: 0x0057BA30
void GraphicsStructures::ObjectNodeCrust::UpdateWorldTransform(void* a, void* b, void* c)
{
    if (attachDependency != 0) {
        reinterpret_cast<Dependency*>(attachDependency)->Update();
        float s = owner->GetScale();
        Math::Vector4f scale;
        scale.x = s;
        scale.y = s;
        scale.z = s;
        unsigned int count = children.size();
        for (unsigned int i = 0; i < count; ++i) {
            Math::Matrix4x4f inv;
            Math::Matrix4x4f tmp;
            children[i]->UpdateWorldTransform(
                &worldMatrix,
                &unk20,
                Math::Matrix4x4f::Multiply(&tmp, &modelSpaceMatrix, reinterpret_cast<Math::Matrix4x4f*>(worldMatrix.InverseScaled(inv.Floats(), &scale.x))));
        }
    } else {
        ObjectNode::UpdateWorldTransform(a, b, c);
    }
}
