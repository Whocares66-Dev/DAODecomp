// Keep incidental owner declarations separate from this file's Object layout.
#define Object DependencyOwnerHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object
#define Umbra ObjectNodeUmbra
#define Object ObjectNodeOwnerHeaderView
#define wstring ObjectNodeWString
#define Matrix4x4f ObjectNodeMatrix4x4f
#define Quaternion ObjectNodeQuaternion
#define Vector3 ObjectNodeVector3
#include "GraphicsStructures/ObjectNode.h"
#undef Umbra
#undef Matrix4x4f
#undef Quaternion
#undef Vector3
#undef wstring
#undef Object
#include "Math/Matrix4x4f.h"
namespace Umbra { class Object { public: void setObjectToCellMatrix(const void*); }; }
// This second verified header supplies the no-argument Boolean Update slot.
#define Dependency CallableDependency
#define ObjectNode DependencyNodeHeaderView
#include "GraphicsStructures/NodeAttachDependency.h"
#undef ObjectNode
#undef Dependency
#include "Math/VectorUA4f.h"
// Candidate for 0x00548ED0 GraphicsStructures::Object::UpdateTransforms.

namespace Math {
__declspec(align(16)) struct Vec3f { float x, y, z; };
// Trivial matrix storage avoids introducing calls to the out-of-line constructor.
__declspec(align(16)) struct TransformStorage { Vector4f row0, row1, row2, row3; };
}

#include "GraphicsStructures/Object.h"

namespace GraphicsStructures {
// the pair of Umbra objects Object::umbraProxy (+0x300) points at
struct UmbraProxy {
    void* first;
    void* second;
};
}

// FUNCTION: 0x00548ED0
bool GraphicsStructures::Object::UpdateTransforms(ECBase::ECDynArray<Graphics::IRenderableNode*>** out)
{

    unsigned char anyPending;
    bool result = false;

    if (GetFlags() & 2)
        return false;
    if (transformsPending != 1)
        goto done;

    union { GraphicsStructures::Dependency** begin; Umbra::Object* proxy; };
    union { GraphicsStructures::Dependency** end; float radius; };
    anyPending = 0;
    dependencies.GetRange(&begin, &end);
    {
        GraphicsStructures::Dependency** it = begin;
        GraphicsStructures::Dependency** last = end;
        if (it != last) {
            do {
                anyPending |= ((GraphicsStructures::CallableDependency*)*it)->Update();
                ++it;
            } while (it != last);
            begin = it;
        }
    }
    if (anyPending != 1) {
        if (forceUpdate != 1 && placeChanged != 1) {
            transformsPending = 0;
            goto done;
        }
    }

    result = true;
    if (Math::VectorUA4f::NotEqualsHomogeneous(&lastPlace, &place))
        SetPlace(&place);
    if (Math::VectorUA4f::NotEquals4(&orientation.x, &lastOrientation.x))
        SetOrientation(&orientation);

    {
        Math::Vec3f s;
        s.x = scale;
        s.y = scale;
        s.z = scale;
        Math::TransformStorage m;
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f*)&m, &orientation.x, &place.x, &s.x);
        if (rootNode != 0) {
            Math::TransformStorage cell;
            rootNode->UpdateWorldTransform(&m, &m, ((Math::Matrix4x4f*)&m)->InverseScaled((float*)&cell, &s.x));
        }
    }

    transformsPending = 0;
    placeChanged = 0;

    dependents.GetRange(&begin, &end);
    if (begin != end) {
        GraphicsStructures::Dependency** it = begin;
        GraphicsStructures::Dependency** last = end;
        for (;;) {
            if ((*it)->targetNode != 0) {
                ((GraphicsStructures::CallableDependency*)*it)->Update();
                if (++it == last) break;
            } else {
                if (++it == last) break;
            }
        }
    }

done:
    if (out != 0)
        *out = &renderableNodes;
    if (umbraProxy != 0) {
        Math::Vector4f center(0.0f, 0.0f, 0.0f);
        if (GetWorldBoundingSphere(&center, &radius)) {
            proxy = (Umbra::Object*)((UmbraProxy*)umbraProxy)->first;
            Math::TransformStorage m2;
            Math::Vec3f rs;
            rs.x = radius;
            rs.y = radius;
            rs.z = radius;
            Math::Matrix4x4f::FromScale((float*)&m2, &rs.x);
            m2.row3.x = center.x;
            m2.row3.y = center.y;
            m2.row3.z = center.z;
            Math::TransformStorage cell = m2;
            proxy->setObjectToCellMatrix((float*)&cell);
            if (((UmbraProxy*)umbraProxy)->second != 0)
                ((Umbra::Object*)((UmbraProxy*)umbraProxy)->second)->setObjectToCellMatrix((float*)&cell);
        }
    }
    return result;
}



