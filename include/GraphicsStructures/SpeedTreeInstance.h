#pragma once
#include "Physics/ISimulatableNode.h"
#include <xmmintrin.h>
#include <dao_x87.h>
#include <math.h>
#include "Math/VectorUA4f.h"
namespace Math { struct Vector3f { float x,y,z; }; struct Vector4f; struct __declspec(align(16)) Matrix4x4f { float m[16]; static void __cdecl FromQuaternionTranslation(Matrix4x4f*,void*,Vector4f*); }; }
class CInstance; class CInstancePhysicsNode : public Physics::ISimulatableNode { public: virtual void GetWorldMatrix(void*); virtual int GetPhysicsActor(); virtual void* GetOwnerSimulatable(); virtual void ClearPhysicsActor(); CInstancePhysicsNode(CInstance*,const Math::Vector3f&,const void*); char pad[0x5c]; };
class __declspec(align(16)) Quaternion { public: static Quaternion* FromYawPitchRoll(Quaternion*,float,float,float); static float Yaw(void*); float x,y,z,w; };
namespace Physics { class ISimulatable { public: virtual ~ISimulatable() {} virtual void GetAnimatable()=0; virtual void SetSimulatableUserData()=0; virtual void GetSimulatableUserData()=0; virtual bool AttachToPhysicsScene(void*)=0; virtual bool DetachFromPhysicsScene(void*)=0; virtual void* FindSimulatableNodeByName(void*)=0; virtual void vf1C()=0; virtual void vf20()=0; virtual void AddGroupsMaskBits()=0; virtual unsigned int GetColumnCount()=0; virtual void SetGroupsMask()=0; virtual void GetPhysicsDescriptionNames()=0; }; }
namespace Math { struct __declspec(align(16)) Vector4f { union { __m128 v; struct { float x,y,z,w; }; }; Vector4f() {} Vector4f(__m128 m):v(m) {} Vector4f(float a,float b,float c) : x(a),y(b),z(c) {} Vector4f(float a,float b,float c,float d):x(a),y(b),z(c),w(d) {} __forceinline Vector4f& operator=(const Vector4f& o) { if(this != &o) { unsigned* d=(unsigned*)this; const unsigned* s=(const unsigned*)&o; d[0]=s[0]; d[1]=s[1]; d[2]=s[2]; d[3]=s[3]; } return *this; } }; }
struct Position : Math::Vector4f { __forceinline Position() { x=0; y=0; z=0; } };
struct Tint : Math::Vector4f { __forceinline Tint() { x=0; y=0; z=0; w=1; } using Math::Vector4f::operator=; };
struct Alpha4 { float v[4]; __forceinline Alpha4() { v[0]=1; v[1]=1; } __forceinline operator float*() { return v; } };
namespace Stub { class Buffer8 { public: Buffer8(); void* ClearDword_0x0(); int data[2]; }; }
class CSpeedTreeRT { public: class SLodValues { public: int branchLod; float kindAlpha0; int frondLod; float kindAlpha1; int leaf0,leaf1; float kindAlpha2,kindAlpha3,fade; SLodValues(); }; void GetLodValues(SLodValues*,float); void GetBoundingBox(float*); int GetNumCollisionObjects(); void GetCollisionObject(int,int*,float*,float*,float*); };
namespace Physics { class RigidBodyPrototype; }
class PhysicsActor { public: virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(void*); };
class PhysicsScene { public: virtual void vf00(int); virtual void* vf04(void*,void*); virtual void vf08(); virtual PhysicsActor* Create(Physics::RigidBodyPrototype*,void*,int); virtual void vf10(); virtual void vf14(PhysicsActor*); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90(); virtual bool vf94(); };
namespace GraphicsStructures { class SpeedTreeModel : public CSpeedTreeRT { public: void FillBillboardInstance(void*,void*); }; typedef Physics::ISimulatableNode SimulatableNode; }
namespace GraphicsStructures {
class SpeedTreeInstance : public Physics::ISimulatable {
public:
    virtual ~SpeedTreeInstance();  // slot 0, 0x005313A0
    virtual void GetAnimatable();
    virtual void SetSimulatableUserData();  /* override slot 2, not yet matched, named after GraphicsStructures::Object::SetSimulatableUserData */
    virtual void GetSimulatableUserData();  /* override slot 3, not yet matched, named after GraphicsStructures::Object::GetSimulatableUserData */
    virtual bool AttachToPhysicsScene(void* scene);  // override slot 4, matched, 0x00531E90
    virtual bool DetachFromPhysicsScene(void* scene);  // override slot 5, matched, 0x0052E350
    virtual void* FindSimulatableNodeByName(void* unused);  // override slot 6, matched, 0x0052E150
    virtual void vf1C();  /* override slot 7, not yet matched */
    virtual void vf20();  /* override slot 8, not yet matched */
    virtual void AddGroupsMaskBits();  /* override slot 9, not yet matched, named after GraphicsStructures::Object::AddGroupsMaskBits */
    virtual unsigned int GetColumnCount();  /* override slot 10, not yet matched, named after G2DA::GetColumnCount */
    virtual void SetGroupsMask();  /* override slot 11, not yet matched, named after GraphicsStructures::Object::SetGroupsMask */
    virtual void GetPhysicsDescriptionNames();  /* override slot 12, not yet matched, named after GraphicsStructures::Object::GetPhysicsDescriptionNames */
    void SetLod(float lod);
    void WriteBillboardLod(void* vertices);
    void GetKindLod(int kind, int* level, float* alpha, int slot);
    bool IsActive();
    bool IsVisible();
    void SetVisible(bool visible);
    void ReleasePhysics();
    void GetBillboardParams(float* outPosition, float* outYaw, float* outScale, float* outTint, int* drawDistance);
    void SetTint(const float* tint);
    void SetLodDistances();
    void UpdateBoundingSphere();
    void UpdateYawVector();
    void SetDrawDistance(unsigned char step);
    void CreatePhysicsActor();
    void UpdateRenderTransform();
    void SetPosition(void* position);
    void SetOrientation(void* quaternion);
    void SetScale(float scale);
    void BuildBillboardData(void* out, unsigned short id);
    SpeedTreeInstance(SpeedTreeModel* model, int id);
    static unsigned int s_windCounter;
    void* ownedBuffer;  // +0x4 own, 2 files
    union { unsigned int flags; struct { unsigned char unk8:1; unsigned char visible:1; }; }; //  // +0x8 own, 2 files; also: unsigned flags (used, 2 files), uint32_t flags (structs.csv, 1 files)
    int serial;  // +0xC own, 2 files
    SpeedTreeModel* model;  // +0x10 own, 2 files; also: CSpeedTreeRT* model (own, 1 files), void* model (own, 1 files), ? model (own, 3 files)
    char pad_0014[0xC];  // +0x14 unproven
    Position position; //  // +0x20 own, 5 files; also: int[4] position (own, 1 files), Vec3 position (own, 1 files), ? px (own, 1 files); overlapped by weaker: ? py +0x24, ? pz +0x28, ? pw +0x2C
    Tint tint;  // +0x30 own, 2 files; also: Vec tint (own, 1 files)
    Tint tintFrond;  // +0x40 own, 1 files; also: Vec tintFrond (own, 1 files)
    Tint tintLeaf;  // +0x50 own, 1 files; also: Vec tintLeaf (own, 1 files)
    float yaw;  // +0x60 own, 5 files; also: ? yaw (own, 1 files)
    float scale;  // +0x64 own, 4 files; also: ? scale (own, 1 files)
    float windMatrixOffset;  // +0x68 own, 2 files
    bool drawBillboard;  // +0x6C own, 2 files; also: bool drawBillboard (own, 1 files), uint8_t drawBillboard (structs.csv, 1 files)
    char pad_006D[0x3];  // +0x6D unproven
    float billboardFade;  // +0x70 own, 4 files
    float lod;  // +0x74 own, 3 files
    int branchLod;  // +0x78 own, 5 files
    int frondLod;  // +0x7C own, 5 files
    int leafLod[2];  // +0x80 own, 5 files
    char pad_0088[0x48];  // +0x88 unproven
    float yawVector[4];  // +0xD0 own, 2 files; also: Math::Vector4f yawVector (structs.csv, 1 files)
    PhysicsScene* physicsScene;  // +0xE0 own, 4 files; also: ? physicsScene (own, 1 files), void* physicsScene (structs.csv, 1 files)
    PhysicsActor* physicsActor;  // +0xE4 own, 3 files; also: void* physicsActor (own, 2 files), ? physicsActor (own, 1 files)
    SimulatableNode* simulatableNode;  // +0xE8 own, 3 files; also: void* simulatableNode (own, 1 files), ? simulatableNode (own, 1 files)
    Alpha4 kindAlpha;  // +0xEC own, 4 files; also: Alpha4 kindAlpha (own, 1 files); overlapped by weaker: Math::Sphere bounds +0xF0
    char pad_00FC[0x4];  // +0xFC unproven
    Position sphereCenter;  // +0x100 own, 1 files; also: Vec3 sphereCenter (own, 1 files)
    float size;  // +0x110 own, 3 files
    unsigned short billboardId;  // +0x114 own, 2 files
    signed char drawDistanceStep;  // +0x116 own, 3 files; also: signed char drawDistanceStep (own, 1 files), uint8_t drawDistanceStep (structs.csv, 1 files)
    char pad_0117[0x1];  // +0x117 unproven
    float nearDistanceSquared;  // +0x118 own, 3 files
    float farDistanceSquared;  // +0x11C own, 3 files
    Stub::Buffer8 field120;  // +0x120 own, 1 files [width from tsv]
    int slotIndex;  // +0x128 own, 1 files
    char pad_012C[0x4];  // +0x12C to the end, unproven
};
}
