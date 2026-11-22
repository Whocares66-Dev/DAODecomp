// Keep incidental owner declarations separate from this file's Object layout.
#define Object DependencyOwnerHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object
#define Umbra ObjectNodeUmbra
#define Object ObjectNodeOwnerHeaderView
#define wstring ObjectNodeWString
#define IMemoryFootprint ObjectNodeMemoryFootprint
#define Matrix4x4f ObjectNodeMatrix4x4f
#define Vector4f ObjectNodeVector4f
#include "GraphicsStructures/ObjectNode.h"
#undef Umbra
#undef Vector4f
#undef Matrix4x4f
#undef IMemoryFootprint
#undef wstring
#undef Object
#include "Math/Matrix4x4f.h"
namespace Umbra { class Object { public: void setObjectToCellMatrix(const void*); }; }
// This second verified header supplies the no-argument Boolean Update slot.
#define Dependency CallableDependency
#define ObjectNode DependencyNodeHeaderView
#define IMemoryFootprint DependencyMemoryFootprint
#include "GraphicsStructures/NodeAttachDependency.h"
#undef IMemoryFootprint
#undef ObjectNode
#undef Dependency
#include "Math/VectorUA4f.h"
// Candidate for 0x00548ED0 GraphicsStructures::Object::UpdateTransforms.

namespace Math {
__declspec(align(16)) struct Vec3f { float x, y, z; };
// Trivial matrix storage avoids introducing calls to the out-of-line constructor.
__declspec(align(16)) struct TransformStorage { Vector4f row0, row1, row2, row3; };
}

namespace Graphics {
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void vf08();
    virtual void GetModelName();
    virtual void SetPlace(const void* place);
    virtual void SetPlaceXYZ();
    virtual void SetPlaceTeleport();
    virtual void SetOrientation(const void* orientation);
    virtual void SetTextureVariant();
    virtual void GetTexturedMeshNames();
    virtual void SetLightmapOnMeshNodes();
    virtual void ApplyLightmapRecords();
    virtual void vfunction12();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void IsInScene();
    virtual void AsAnimatable();
    virtual void AsAnimatable2();
    virtual void AsSimulatable();
    virtual void AsSimulatable2();
    virtual void AsRenderable();
    virtual void AsRenderable2();
    virtual void AsFaceAnimatable();
    virtual void GetSingleMeshInterface();
    virtual void GetNodesOfKind();
    virtual void GetCrustMap();
    virtual void FindRenderableNodeByName();
    virtual void HasNodeOfKind();
    virtual void FindCrustHookNodeByName();
    virtual void FindCrustHookNode();
    virtual void vf80();
    virtual void vf84();
    virtual void HasTriggerSubObject();
    virtual void SetKinematic();
    virtual void SetDynamic();
    virtual void SetRoom();
    virtual void SetRoomId();
    virtual void SetFlagBits();
    virtual void ClearFlagBits();
    virtual unsigned int GetFlags();
};
}

namespace GraphicsStructures {
struct UmbraProxy {
    void* first;
    void* second;
};

class Object {
public:
    virtual bool UpdateTransforms(int* out);
    virtual void vf04();
    virtual void GetAnimatable();
    virtual void GetPlace();
    virtual void GetOrientation();
    virtual void GetBounds();
    virtual void GetWorldBoundingBoxCorners();
    virtual bool GetWorldBoundingSphere(void* center, void* radius);
    virtual ~Object();

private:
    Graphics::IBaseObject base4;
    int pad8[(0x54 - 8) / 4];
    ObjectNode* rootNode;
    float scale;
    Core::Vector renderableNodes;
    int pad6c[(0xe8 - 0x6c) / 4];
    unsigned char placeChanged;
    unsigned char transformsPending;
    unsigned char forceUpdate;
    unsigned char padEB[0xfc - 0xeb];
    Math::Vector4f place;
    Math::Vector4f lastPlace;
    Math::Vector4f orientation;
    Math::Vector4f lastOrientation;
    int pad13c[(0x1f4 - 0x13c) / 4];
    Core::Vector dependencies;
    int pad204[(0x260 - 0x204) / 4];
    Core::Vector dependents;
    int pad270[(0x2fc - 0x270) / 4];
    UmbraProxy* umbraProxy;
};
}

// FUNCTION: 0x00548ED0
bool GraphicsStructures::Object::UpdateTransforms(int* out)
{

    unsigned char anyPending;
    bool result = false;

    if (base4.GetFlags() & 2)
        return false;
    if (transformsPending != 1)
        goto done;

    union { GraphicsStructures::Dependency** begin; Umbra::Object* proxy; };
    union { GraphicsStructures::Dependency** end; float radius; };
    anyPending = 0;
    dependencies.GetVectorRange(&begin, &end);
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
        base4.SetPlace(&place);
    if (Math::VectorUA4f::NotEquals4(&orientation.x, &lastOrientation.x))
        base4.SetOrientation(&orientation);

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

    dependents.GetVectorRange(&begin, &end);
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
        *out = (int)&renderableNodes;
    if (umbraProxy != 0) {
        Math::Vec3f center;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        if (GetWorldBoundingSphere(&center, &radius)) {
            proxy = (Umbra::Object*)umbraProxy->first;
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
            if (umbraProxy->second != 0)
                ((Umbra::Object*)umbraProxy->second)->setObjectToCellMatrix((float*)&cell);
        }
    }
    return result;
}



