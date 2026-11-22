// Candidate for 0x006B11D0 CCCreature::UpdateControllerExtents. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
#include <math.h>
// The graphics header supplies a separate virtual interface for the scene.
#define PhysicsScene PhysicsSceneInterface
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#undef PhysicsScene
#include "Physics/PhysicsControllerCapsule.h"  // verified class header (tools/adopt.py)

// The shared header declares only the size constructor. Initialize the empty
// pointer vector inline, retaining the original empty-vector construction.
template<> __forceinline std::vector<void*>::vector(unsigned n)
    : first(0), last(0), capacity(0)
{
    if (n != 0) resize(n);
}

namespace SmartData {
class Attribute {
public:
    int unk0;
    int Get();
};
}

__declspec(align(16)) struct Vec4p {
    float x, y, z, w;
};

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
    Vec4f() : x(0), y(0), z(0) {}
};

class CCArea {
public:
    char pad0[0x62C];
    Graphics::ISceneInstance* scene;  // 0x62C
};

class CCCreature {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual CCArea* GetArea();  // slot 40

    SmartData::Attribute attr4;      // 0x004
    char pad1[0x770 - 8];
    Physics::PhysicsControllerCapsule* physicsController;  // 0x770
    char pad2[0x77C - 0x774];
    float controllerRadius;          // 0x77C
    float controllerHeight;          // 0x780

    void UpdateControllerExtents();
};

// FUNCTION: 0x006B11D0
void CCCreature::UpdateControllerExtents()
{
    Physics::PhysicsControllerCapsule* pc;
    float initialRadius;
    float initialHeight;
    float radius;
    float height;
    float acceptedRadius;
    float acceptedHeight;
    bool changed;
    bool overlaps;
    Physics::PhysicsSceneInterface* scene;
    typedef int (__thiscall *ControllerQuery)(Physics::PhysicsControllerCapsule*);
    typedef bool (__thiscall *OverlapQuery)(Physics::PhysicsSceneInterface*, Vec4f*, Vec4f*, float, unsigned, int, void*);
    Vec4p tmp;

    if (((controllerRadius != -1.0f) || (controllerHeight != -1.0f)) &&
        (physicsController != 0) && ((*reinterpret_cast<ControllerQuery**>(physicsController))[2](physicsController) == 0))
    {
        pc = physicsController;
        initialRadius = pc->GetRadius();
        initialHeight = pc->GetHeight();
        Vec4f a;
        changed = true;
        Vec4f b;
        CCArea* area = GetArea();
        if (area != 0 && area->scene != 0)
        {
            scene = static_cast<Physics::PhysicsSceneInterface*>(area->scene->GetPhysicsScene(0));
            if (scene != 0)
            {
                radius = initialRadius;
                acceptedRadius = radius;
                height = initialHeight;
                acceptedHeight = height;
                std::vector<void*> filter(0);
                void* attrPtr = (void*)attr4.Get();
                filter.push_back(attrPtr);
                do {
                    if (!changed) break;
                    changed = false;
                    if (controllerRadius != -1.0f) {
                        if (controllerRadius > radius) {
                            // Keep the clamp in double precision until storing the extent.
                            double next = radius + 0.10000000149011612;
                            if (controllerRadius < next) next = controllerRadius;
                            radius = (float)next;
                            changed = true;
                        } else if (controllerRadius < radius) {
                            double next = radius - 0.10000000149011612;
                            if (controllerRadius > next) next = controllerRadius;
                            radius = (float)next;
                            changed = true;
                        }
                    }
                    if (controllerHeight != -1.0f) {
                        if (controllerHeight > height) {
                            double next = height + 0.10000000149011612;
                            if (controllerHeight < next) next = controllerHeight;
                            height = (float)next;
                            changed = true;
                        } else if (controllerHeight < height) {
                            double next = height - 0.10000000149011612;
                            if (controllerHeight > next) next = controllerHeight;
                            height = (float)next;
                            changed = true;
                        }
                    }
                    float* p = pc->GetDebugPosition((float*)&tmp);
                    *(__m128*)&a = *(__m128*)p;
                    *(__m128*)&b = *(__m128*)&a;
                    a.z += height * 0.5;
                    b.z -= height * 0.5;
                    overlaps = (*reinterpret_cast<OverlapQuery**>(scene))[13](scene, &b, &a, radius, 0x11024, 0, &filter);
                    if (!overlaps) { acceptedRadius = radius; acceptedHeight = height; }
                } while (!overlaps);
                if (initialRadius != acceptedRadius) {
                    pc->SetRadius(acceptedRadius);
                    float d = fabsf(controllerRadius - acceptedRadius);
                    if (d <= 1e-06f) controllerRadius = -1.0f;
                }
                if (initialHeight != acceptedHeight) {
                    pc->SetHeight(acceptedHeight);
                    float d = fabsf(controllerHeight - acceptedHeight);
                    if (d <= 1e-06f) controllerHeight = -1.0f;
                }
            }
        }
    }
}


