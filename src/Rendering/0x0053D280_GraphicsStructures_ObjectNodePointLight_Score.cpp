#include <xmmintrin.h>
#include <math.h>
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};

float FastSqrtNoRefine(float x);
float ReciprocalNR(float x);
}

namespace {
// One-word stand-in for the position argument. Its copy constructor keeps the
// reference in its incoming stack slot across the virtual GetPosition call.
struct PositionRef {
    const Math::Vector4f& point;

    __forceinline PositionRef(const Math::Vector4f& value) : point(value) {}
    __forceinline PositionRef(const PositionRef& other) : point(other.point) {}
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
    int pad10[(0x180 - 0x10) / 4];
public:
    virtual void GetKind();
    virtual void* GetExportValue(int id, unsigned char* found);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void* scene);
    virtual void AttachPhysicsActors(void* scene);
    virtual void DetachPhysicsActors(void* scene);
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void* visitor);
    virtual void GetWorldTranslationXYZ(float* xyz);
    virtual void CopyLocalTransformFrom(const void* other);
    virtual void GetSimulatableNode();
    virtual void SetOwner(void* owner);
};

class ILight {
public:
    virtual ~ILight();
    virtual void MarkPriority() = 0;
    virtual void GetPosition(float* pos) = 0;
};

class ObjectNodeLight : public ObjectNode, public ILight {
public:
    float score;
    char pad188[0x197 - 0x188];
    unsigned char version;

    virtual void Score(PositionRef center, float size, int room, int otherRoom) = 0;
    bool PassesRoomTest(int roomId);
};

class ObjectNodePointLight : public ObjectNodeLight {
public:
    char pad198[0x1b0 - 0x198];
    float radius, intensity, brightness;
    virtual void Score(PositionRef center, float size, int room, int otherRoom);
};
}

// FUNCTION: 0x0053D280
void GraphicsStructures::ObjectNodePointLight::Score(PositionRef center, float size, int room, int otherRoom)
{
    Math::Vector4f position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    GetPosition(&position.x);

    float reach = radius + size;
    Math::Vector4f delta;
    _mm_store_ps(&delta.x, _mm_sub_ps(_mm_load_ps(&position.x), _mm_load_ps(&center.point.x)));
    float distance = (delta.x * delta.x + delta.y * delta.y) + delta.z * delta.z;
    float reachSquared = reach * reach;
    if (distance > reachSquared) {
        score = 0.0f;
        return;
    }
    if (!PassesRoomTest(room) && (otherRoom == -1 || !PassesRoomTest(otherRoom))) {
        score = 0.0f;
        return;
    }

    distance = Math::FastSqrtNoRefine(distance);
    if (version == 0) {
        score = (float)fabs((double)intensity) * (float)(reach - distance);
        return;
    }
    if (version == 1) {
        score = (float)((reach - distance) * Math::ReciprocalNR(reach))
              * ((float)fabs((double)intensity) * brightness);
    }
}
