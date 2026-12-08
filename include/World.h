#pragma once
#include <stddef.h>
#include "Math/Vector4f.h"
namespace ECBase { template <class T> class ECDynArray; }
#include <vector>

class CCObject;
namespace EC
{
class ModelPlacement;
}
namespace Gff4
{
class StructReader;
}
namespace Math
{
class CollisionOutputParameter;
}
namespace Physics
{
class IPhysicsScene;
class ISimulatable;
} // namespace Physics

// World: collision/raycast query service at CClientExoApp+0x10C (sizeof 1,
// empty class).
class World
{
  public:
    // World::RaycastHit (sizeof 0x30, 16-aligned): result of World::Raycast, ClassifyHit and the nearest-hit queries.
    __declspec(align(16)) class RaycastHit
    {
      public:
        RaycastHit();                                 // 0x00648B10
        RaycastHit(const RaycastHit &src);            // folded with operator=
        RaycastHit &operator=(const RaycastHit &src); // 0x0070B4F0, ret 4: returns this

        Math::Vector4f position;                 // +0x00 (constructor: x, y, z zeroed as floats; copied as 3 floats)
        int type;                                // +0x10 (constructor: 0)
        int objectId;                            // +0x14 (constructor: -1)
        unsigned char isWalkable;                // +0x18 (constructor: 0)
        int reserved1C;                          // +0x1C (constructor: 0)
        Physics::ISimulatable *ownerSimulatable; // +0x20
        int collisionFlags;                      // +0x24
        int soundMaterial;                       // +0x28
        int unk2C;                               // +0x2C
    };

    World();  // 0x0079AF30 (the shared return-this stub; new 1 in CClientExoApp::Initialize 0x005DB8A6)
    ~World(); // 0x005BDCF0 (folded destructor)
    Physics::IPhysicsScene *CurrentScene(); // 0x00648B30
    void ClassifyHit(RaycastHit *out,
                     Math::CollisionOutputParameter *hit);                                             // 0x00648B70
    void CollectRayHits(void *hits, const float *from, const float *to, unsigned int mask, bool flag); // 0x00648BD0
    void OverlapSphere(ECBase::ECDynArray<Math::CollisionOutputParameter> *hits, const float *center, float radius,
                       unsigned int mask); // 0x00648C00
    bool RaycastClosest(RaycastHit *out, const float *from, const float *to,
                        unsigned int mask); // 0x00648C60
    bool IsRayClear(const float *from, const float *to, unsigned int mask,
                    float radius); // 0x00648DA0
    void RaycastObjectIds(ECBase::ECDynArray<unsigned int> *ids, const float *from, const float *to,
                          unsigned int mask); // 0x00648FC0
    bool SweepCapsuleNearest(RaycastHit *out, const Math::Vector4f *from, const float *to, float radius, unsigned int mask,
                             int mode); // 0x00649280
    bool OverlapSphereNearest(RaycastHit *out, const Math::Vector4f *center, float radius,
                              unsigned int mask); // 0x006493E0
    int Raycast(RaycastHit *out, int maxHits, Math::Vector4f *from, Math::Vector4f *dir, int mask, bool flag,
                Physics::IPhysicsScene *scene); // 0x006497A0
    static int __cdecl CompareHitsByCameraDistance(const void *a,
                                                   const void *b); // 0x0070B1A0
    static float __cdecl DistanceToCamera(CCObject *object, ...);  // 0x007C4E20
    static int __cdecl ObjectScreenX(CCObject *object);            // 0x007C4EB0
    static void __stdcall ReadScatterObject(Gff4::StructReader *reader,
                                            EC::ModelPlacement *placement); // 0x00A288E0
};

typedef char World__RaycastHit_size_0x30[sizeof(World::RaycastHit) == 0x30 ? 1 : -1];
typedef char World__RaycastHit_off_id[offsetof(World::RaycastHit, objectId) == 0x14 ? 1 : -1];
typedef char World__RaycastHit_off_reserved1C[offsetof(World::RaycastHit, reserved1C) == 0x1C ? 1 : -1];
