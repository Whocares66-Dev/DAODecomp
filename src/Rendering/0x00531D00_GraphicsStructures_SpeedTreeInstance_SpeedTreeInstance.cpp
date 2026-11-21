// Candidate for 0x00531D00 GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance

__forceinline void* operator new(unsigned int, void* p) { __assume(p != 0); return p; }
__forceinline void operator delete(void*, void*) {}

extern "C" {
    __int64 __cdecl _time64(__int64 *timer);
    void __cdecl srand(unsigned int seed);
    int __cdecl rand();
}

namespace Stub {
class Buffer8 {
public:
    Buffer8();
    void* ClearDword_0x0();

    int data[2];
};
}

namespace Physics {
class ISimulatable {
public:
    virtual ~ISimulatable();
    virtual void GetAnimatable() = 0;
    virtual void SetSimulatableUserData() = 0;
    virtual void GetSimulatableUserData() = 0;
    virtual bool AttachToPhysicsScene(void*) = 0;
    virtual bool DetachFromPhysicsScene(void*) = 0;
    virtual void* FindSimulatableNodeByName(void*) = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void AddGroupsMaskBits() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void SetGroupsMask() = 0;
    virtual void GetPhysicsDescriptionNames() = 0;
};
}

struct Vec { float x,y,z,w; __forceinline Vec() : x(0), y(0), z(0), w(1) {} };

struct Vec3 { float x,y,z,w; __forceinline Vec3() : x(0), y(0), z(0) {} };

struct Alpha4 { float a,b,c,d; __forceinline Alpha4() : a(1), b(1) {} };

namespace GraphicsStructures {
class SpeedTreeModel;
class PhysicsScene;
class PhysicsActor;
class SimulatableNode;
class SpeedTreeInstance : public Physics::ISimulatable {
public:
    SpeedTreeInstance(SpeedTreeModel* model, int id);
    virtual ~SpeedTreeInstance();
    virtual void GetAnimatable();
    virtual void SetSimulatableUserData();
    virtual void GetSimulatableUserData();
    virtual bool AttachToPhysicsScene(void* scene);
    virtual bool DetachFromPhysicsScene(void* scene);
    virtual void* FindSimulatableNodeByName(void* unused);
    virtual void vf1C();
    virtual void vf20();
    virtual void AddGroupsMaskBits();
    virtual unsigned int GetColumnCount();
    virtual void SetGroupsMask();
    virtual void GetPhysicsDescriptionNames();

    void* ownedBuffer;
    unsigned int flags;
    int serial;
    SpeedTreeModel* model;
    int pad0[3];
    Vec3 position;
    Vec tint;
    Vec tintFrond;
    Vec tintLeaf;
    float yaw;
    float scale;
    float windMatrixOffset;
    unsigned char drawBillboard;
    char pad3[3];
    float billboardFade;
    float lod;
    int branchLod;
    int frondLod;
    int leafLod[2];
    int pad1[0x48 / 4];
    float yawVector[4];
    PhysicsScene* physicsScene;
    PhysicsActor* physicsActor;
    SimulatableNode* simulatableNode;
    Alpha4 kindAlpha;
    int padFC;
    Vec3 sphereCenter;
    float size;
    unsigned short billboardId;
    unsigned char drawDistanceStep;
    float nearDistanceSquared;
    float farDistanceSquared;
    Stub::Buffer8 field120;
    int slotIndex;
    int pad2[1];

    static unsigned int s_windCounter;
    void SetDrawDistance(unsigned char step);
    void UpdateYawVector();
    void SetLodDistances();
};
}

unsigned int GraphicsStructures::SpeedTreeInstance::s_windCounter;

extern float g_treeLodDistances;
extern float DAT_00bf73e4;
extern float DAT_00bf73e8;
extern float DAT_00bf73ec;


void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    static const float s_maxLodSize = 30.0f;
    static const double s_sizeRange = 28.0;
    static const float s_nearDistanceScaleByDrawDistance[4] = { 1.0f, 1.5f, 2.0f, 0.001f };
    static const float s_farDistanceScaleByDrawDistance[4] = { 1.0f, 1.5f, 2.0f, 0.004f };

    float fVar1 = size;
    float local8 = (fVar1 > 2.0f) ? fVar1 : 2.0f;
    if (local8 < 30.0) {
        if (!(fVar1 > 2.0f)) {
            fVar1 = 2.0f;
        }
    } else {
        fVar1 = s_maxLodSize;
    }
    int iVar2 = drawDistanceStep * 4;
    float t = (float)(((double)fVar1 - 2.0) / s_sizeRange);
    float nearLerp = (DAT_00bf73e4 - g_treeLodDistances) * t + g_treeLodDistances;
    float nearD = nearLerp * *(float*)((char*)s_nearDistanceScaleByDrawDistance + iVar2);
    float farLerp = (DAT_00bf73ec - DAT_00bf73e8) * t + DAT_00bf73e8;
    float farD = farLerp * *(float*)((char*)s_farDistanceScaleByDrawDistance + iVar2);
    nearDistanceSquared = nearD * nearD;
    farDistanceSquared = farD * farD;
}

void GraphicsStructures::SpeedTreeInstance::SetDrawDistance(unsigned char step) { drawDistanceStep = step; SetLodDistances(); }

// FUNCTION: 0x00531D00
GraphicsStructures::SpeedTreeInstance::SpeedTreeInstance(SpeedTreeModel* m, int id) : model(m), flags(3), serial(id), ownedBuffer(0), yaw(0), scale(1), windMatrixOffset(0), drawBillboard(0), billboardFade(1), lod(0), branchLod(0), frondLod(0), physicsScene(0), physicsActor(0), simulatableNode(0), billboardId(0xffff)
{

    unsigned int counter = s_windCounter;
    slotIndex = counter % 5;
    (volatile float&)tint.x = 1.0;
    tint.y = 1.0;
    s_windCounter = counter + 1;
    tint.z = 1.0;
    tint.w = 1.0;
    tintFrond.x = 1.0;
    tintFrond.y = 1.0;
    tintFrond.z = 1.0;
    tintFrond.w = 1.0;
    tintLeaf.x = 1.0;
    tintLeaf.y = 1.0;
    tintLeaf.z = 1.0;
    tintLeaf.w = 1.0;
    srand((unsigned int)_time64(0));
    windMatrixOffset = (float)(rand() % 10) / 10.0;
    SetDrawDistance(0);
    UpdateYawVector();
}

