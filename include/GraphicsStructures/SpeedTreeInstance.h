#pragma once
#include "Math/Vector4f.h"
#include "Physics/ISimulatable.h"
#include "Physics/ISimulatableNode.h"
#include <xmmintrin.h>
#include <dao_x87.h>
#include <math.h>
#include "Math/VectorUA4f.h"
#include "CInstancePhysicsNode.h"
#include "Quaternion.h"
class CInstance;
struct Position : Math::Vector4f
{
    __forceinline Position()
    {
        x = 0;
        y = 0;
        z = 0;
    }
};
struct Tint : Math::Vector4f
{
    __forceinline Tint()
    {
        x = 0;
        y = 0;
        z = 0;
        w = 1;
    }
    using Math::Vector4f::operator=;
};
struct Alpha4
{
    float v[4];
    __forceinline Alpha4()
    {
        v[0] = 1;
        v[1] = 1;
    }
    __forceinline operator float *()
    {
        return v;
    }
};
#include "CSpeedTreeRT.h"
namespace Physics
{
class RigidBodyPrototype;
}
namespace Physics
{
class PhysicsObject;
class PhysicsActor;
} // namespace Physics
#include "GraphicsStructures/SpeedTreeModel.h"
namespace Physics { class IPhysicsScene; }
class CSpeedWind;
namespace ECBase { template <class T> class ECDynArray; }
namespace GraphicsStructures
{
typedef Physics::ISimulatableNode SimulatableNode;
}
namespace GraphicsStructures
{
class SpeedTreeInstance : public Physics::ISimulatable
{
  public:
    virtual ~SpeedTreeInstance(); // slot 0, 0x005313A0
    virtual Graphics::IAnimatable *GetAnimatable();
    virtual void SetSimulatableUserData(void *value); /* override slot 2, not yet matched, named after
                                                         GraphicsStructures::Object::SetSimulatableUserData */
    virtual void *GetSimulatableUserData();           /* override slot 3, not yet matched, named after
                                                         GraphicsStructures::Object::GetSimulatableUserData
                                                       */
    virtual bool AttachToPhysicsScene(Physics::IPhysicsScene *scene);   // override slot 4, matched, 0x00531E90
    virtual bool DetachFromPhysicsScene(Physics::IPhysicsScene *scene); // override slot 5, matched, 0x0052E350
    virtual Physics::ISimulatableNode *FindSimulatableNodeByName(
        const ECBase::ECString *name);                 // override slot 6, matched, 0x0052E150
    virtual void vf1C(unsigned int value);             /* override slot 7, not yet matched */
    virtual unsigned int vf20();                       /* override slot 8, not yet matched */
    virtual void AddGroupsMaskBits(unsigned int bits); /* override slot 9, not yet matched, named after
                                                          GraphicsStructures::Object::AddGroupsMaskBits */
    virtual unsigned int GetColumnCount();             /* override slot 10, not yet matched,
                                                          named after G2DA::GetColumnCount */
    virtual void SetGroupsMask(unsigned int mask);     /* override slot 11, not yet matched, named after
                                                          GraphicsStructures::Object::SetGroupsMask */
    virtual unsigned int GetPhysicsDescriptionNames(
        ECBase::ECDynArray<ECBase::ECString> *outNames); /* override slot 12, not yet matched, named after
                            GraphicsStructures::Object::GetPhysicsDescriptionNames
                          */
    void SetLod(float lod);
    void WriteBillboardLod(float *vertices);
    void GetKindLod(int kind, int *level, float *alpha, int slot);
    bool IsActive();
    bool IsVisible();
    void SetVisible(bool visible);
    void ReleasePhysics();
    void GetBillboardParams(float *outPosition, float *outYaw, float *outScale, float *outTint, int *drawDistance);
    void SetTint(const float *tint);
    void SetLodDistances();
    void UpdateBoundingSphere();
    void UpdateYawVector();
    void SetDrawDistance(int step);
    void CreatePhysicsActor();
    void UpdateRenderTransform();
    void SetPosition(float *position);
    void SetOrientation(Quaternion *quaternion);
    void SetScale(float scale);
    void BuildBillboardData(Math::VectorUA4f *out, unsigned short id);
    SpeedTreeInstance(SpeedTreeModel *model, int id);
    static unsigned int s_windCounter;
    CSpeedWind *ownedBuffer; // +0x4
    union {
        unsigned int flags;
        struct
        {
            unsigned char unk8 : 1;
            unsigned char visible : 1;
        };
    }; // +0x8
    int serial;             // +0xC
    SpeedTreeModel *model;  // +0x10
    char pad_0014[0xC];     // +0x14 unproven
    Position position;      // +0x20
    Tint tint;              // +0x30
    Tint tintFrond;         // +0x40
    Tint tintLeaf;          // +0x50
    float yaw;              // +0x60
    float scale;            // +0x64
    float windMatrixOffset; // +0x68
    bool drawBillboard;     // +0x6C
    char pad_006D[0x3];     // +0x6D unproven
    float billboardFade;    // +0x70
    float lod;              // +0x74
    int branchLod;          // +0x78
    int frondLod;           // +0x7C
    int leafLod[2];         // +0x80
    char pad_0088[8];
    __m128 renderTransform[4]; // +0x88 unproven
    float yawVector[4];        // +0xD0
    // +0xE0: the physics object the scene made for this tree
    // (IPhysicsScene::CreatePhysicsObject, scene slot 1): its slot 0 deletes it,
    // slot 3 creates the actor from a RigidBodyPrototype, slot 5 releases the
    // actor
    Physics::PhysicsObject *physicsObject;
    Physics::PhysicsActor *physicsActor; // +0xE4
    SimulatableNode *simulatableNode;    // +0xE8
    Alpha4 kindAlpha;                    // +0xEC
    char pad_00FC[0x4];                  // +0xFC unproven
    Position sphereCenter;               // +0x100
    float size;                          // +0x110
    unsigned short billboardId;          // +0x114
    signed char drawDistanceStep;        // +0x116
    char pad_0117[0x1];                  // +0x117 unproven
    float nearDistanceSquared;           // +0x118
    float farDistanceSquared;            // +0x11C
    int field120[2];                     // +0x120
    int slotIndex;                       // +0x128
    char pad_012C[0x4];                  // +0x12C to the end, unproven
};
} // namespace GraphicsStructures
