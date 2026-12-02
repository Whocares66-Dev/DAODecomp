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
    virtual bool AttachToPhysicsScene(void *scene);   // override slot 4, matched, 0x00531E90
    virtual bool DetachFromPhysicsScene(void *scene); // override slot 5, matched, 0x0052E350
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
        void *outNames); /* override slot 12, not yet matched, named after
                            GraphicsStructures::Object::GetPhysicsDescriptionNames
                          */
    void SetLod(float lod);
    void WriteBillboardLod(void *vertices);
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
    void SetPosition(void *position);
    void SetOrientation(Quaternion *quaternion);
    void SetScale(float scale);
    void BuildBillboardData(void *out, unsigned short id);
    SpeedTreeInstance(SpeedTreeModel *model, int id);
    static unsigned int s_windCounter;
    void *ownedBuffer; // +0x4 own, 2 files
    union {
        unsigned int flags;
        struct
        {
            unsigned char unk8 : 1;
            unsigned char visible : 1;
        };
    }; //  // +0x8 own, 2 files; also: unsigned flags (used, 2 files), uint32_t
       //  flags (structs.csv, 1 files)
    int serial;             // +0xC own, 2 files
    SpeedTreeModel *model;  // +0x10 own, 2 files; also: CSpeedTreeRT* model (own, 1 files),
                            // void* model (own, 1 files), ? model (own, 3 files)
    char pad_0014[0xC];     // +0x14 unproven
    Position position;      //  // +0x20 own, 5 files; also: int[4] position (own, 1 files),
                            //  Vec3 position (own, 1 files), ? px (own, 1 files);
                            //  overlapped by weaker: ? py +0x24, ? pz +0x28, ? pw +0x2C
    Tint tint;              // +0x30 own, 2 files; also: Vec tint (own, 1 files)
    Tint tintFrond;         // +0x40 own, 1 files; also: Vec tintFrond (own, 1 files)
    Tint tintLeaf;          // +0x50 own, 1 files; also: Vec tintLeaf (own, 1 files)
    float yaw;              // +0x60 own, 5 files; also: ? yaw (own, 1 files)
    float scale;            // +0x64 own, 4 files; also: ? scale (own, 1 files)
    float windMatrixOffset; // +0x68 own, 2 files
    bool drawBillboard;     // +0x6C own, 2 files; also: bool drawBillboard (own, 1
                            // files), uint8_t drawBillboard (structs.csv, 1 files)
    char pad_006D[0x3];     // +0x6D unproven
    float billboardFade;    // +0x70 own, 4 files
    float lod;              // +0x74 own, 3 files
    int branchLod;          // +0x78 own, 5 files
    int frondLod;           // +0x7C own, 5 files
    int leafLod[2];         // +0x80 own, 5 files
    char pad_0088[8];
    __m128 renderTransform[4]; // +0x88 unproven
    float yawVector[4];        // +0xD0 own, 2 files; also: Math::Vector4f yawVector
                               // (structs.csv, 1 files)
    // +0xE0: the physics object the scene made for this tree
    // (IPhysicsScene::CreatePhysicsObject, scene slot 1): its slot 0 deletes it,
    // slot 3 creates the actor from a RigidBodyPrototype, slot 5 releases the
    // actor
    Physics::PhysicsObject *physicsObject;
    Physics::PhysicsActor *physicsActor; // +0xE4 own, 3 files; also: void* physicsActor (own, 2
                                         // files), ? physicsActor (own, 1 files)
    SimulatableNode *simulatableNode;    // +0xE8 own, 3 files; also: void* simulatableNode (own,
                                         // 1 files), ? simulatableNode (own, 1 files)
    Alpha4 kindAlpha;                    // +0xEC own, 4 files; also: Alpha4 kindAlpha (own, 1
                                         // files); overlapped by weaker: Math::Sphere bounds +0xF0
    char pad_00FC[0x4];                  // +0xFC unproven
    Position sphereCenter;               // +0x100 own, 1 files; also: Vec3 sphereCenter (own, 1
                                         // files)
    float size;                          // +0x110 own, 3 files
    unsigned short billboardId;          // +0x114 own, 2 files
    signed char drawDistanceStep;        // +0x116 own, 3 files; also: signed char
                                         // drawDistanceStep (own, 1 files), uint8_t
                                         // drawDistanceStep (structs.csv, 1 files)
    char pad_0117[0x1];                  // +0x117 unproven
    float nearDistanceSquared;           // +0x118 own, 3 files
    float farDistanceSquared;            // +0x11C own, 3 files
    int field120[2];                     // +0x120 own, 1 files [width from tsv]
    int slotIndex;                       // +0x128 own, 1 files
    char pad_012C[0x4];                  // +0x12C to the end, unproven
};
} // namespace GraphicsStructures
