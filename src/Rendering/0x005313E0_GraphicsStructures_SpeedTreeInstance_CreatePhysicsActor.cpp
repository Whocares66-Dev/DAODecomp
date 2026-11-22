void* __cdecl operator_new(unsigned int size);
inline void* operator new(unsigned int size) { return operator_new(size); }
struct __declspec(align(16)) V3 { float x, y, z; __forceinline void Set(float a, float b, float c) { x = a; y = b; z = c; } };
struct V4 { float x, y, z, w; __forceinline void Set(float a, float b, float c) { x = a; y = b; z = c; } };
struct __declspec(align(16)) A16 { float v[4]; };
class CSpeedTreeRT { public: int GetNumCollisionObjects(); void GetCollisionObject(int i, int* type, float* pos, float* dim, float* rot); };
struct IntVec4 { int x, y, z, w; };
struct Vec4;
namespace Physics {
class ShapePrototype { public: char pad[0xD0]; unsigned unkD0; char pad2[0xF0 - 0xD4]; void SetPose(const IntVec4& pos, const Vec4& rot); };
class BoxShapePrototype : public ShapePrototype { public: BoxShapePrototype(float* src); };
class CapsuleShapePrototype : public ShapePrototype { public: CapsuleShapePrototype(float r, float h); };
class SphereShapePrototype : public ShapePrototype { public: SphereShapePrototype(float r); };
class RigidBodyPrototype { public: char pad0[0x50]; int f50; char pad1[0xC]; int f60; char pad2[0x20]; RigidBodyPrototype(); ~RigidBodyPrototype(); };
}
namespace Eclipse { class IGraphicsInternal { public: void RegisterObject(unsigned int obj); }; }
#include "Math/VectorUA4f.h"
#include "CInstancePhysicsNode.h"
#include "Physics/ISimulatable.h"
#include "Quaternion.h"
class PhysicsActor;
class PhysicsScene { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual PhysicsActor* Create(Physics::RigidBodyPrototype* proto, void* name, int flag); };
namespace GraphicsStructures { class SpeedTreeInstance : public Physics::ISimulatable { public: char pad0[0xc]; CSpeedTreeRT* model; char pad00[0x20 - 0x14]; float px, py, pz, pw; char pad1a[0x60 - 0x30]; float yaw; float scale; char pad1[0xE0 - 0x68]; PhysicsScene* physicsScene; PhysicsActor* physicsActor; Physics::ISimulatableNode* simulatableNode; void CreatePhysicsActor(); void UpdateBoundingSphere(); }; }
// FUNCTION: 0x005313E0
void GraphicsStructures::SpeedTreeInstance::CreatePhysicsActor()
{
    if (physicsScene && !physicsActor) {
        int n = model->GetNumCollisionObjects();
        if (n != 0) {
            Physics::RigidBodyPrototype proto;
            V4 p;
            float dim[3];
            int type;
            V3 dims;
            float pos[3];
            float rot[3];
            A16 q2;
            A16 q;
            dims.x = 0.0f;
            dims.y = 0.0f;
            dims.z = 0.0f;
            Physics::ShapePrototype* shape = 0;
            proto.f50 = 2;
            proto.f60 = 5;
            for (int i = 0; i < n; i++) {
                model->GetCollisionObject(i, &type, pos, dim, rot);
                switch (type) {
                case 2: {
                    dims.Set(scale * dim[0], scale * dim[1], scale * dim[2]);
                    shape = new Physics::BoxShapePrototype(&dims.x);
                    break;
                }
                case 0:
                    shape = new Physics::SphereShapePrototype(scale * dim[0]);
                    break;
                case 1:
                    shape = new Physics::CapsuleShapePrototype(scale * dim[0], scale * dim[1]);
                    break;
                }
                if (shape) {
                    p.Set(scale * pos[0], scale * pos[1], scale * pos[2]);
                    p.w = 1.0f;
                    shape->SetPose(*(const IntVec4*)&p, *(const Vec4*)Quaternion::FromYawPitchRoll((Quaternion*)&q, (float)(rot[0] * 0.017453279346227646), (float)(rot[1] * 0.017453279346227646), (float)(rot[2] * 0.017453279346227646)));
                    shape->unkD0 = 0x1001020;
                    ((Eclipse::IGraphicsInternal*)&proto)->RegisterObject((unsigned)shape);
                    shape = 0;
                }
            }
            Quaternion::FromYawPitchRoll((Quaternion*)&q2, 0.0f, 0.0f, yaw);
            p.x = px;
            p.y = py;
            p.z = pz;
            p.w = 1.0f;
            __declspec(align(16)) Math::VectorUA4f vec(&p);
            simulatableNode = new CInstancePhysicsNode((CInstance*)this, *(const Math::Vector3f*)&vec, &q2);
            PhysicsScene* scene = physicsScene;
            CSpeedTreeRT* tree = model;
            char* name = (char*)tree + 0x1c8;
            physicsActor = scene->Create(&proto, name, 0);
            UpdateBoundingSphere();
        }
    }
}
