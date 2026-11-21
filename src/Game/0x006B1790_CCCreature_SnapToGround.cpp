// Candidate for 0x006B1790 CCCreature::SnapToGround.

namespace Math { struct Vector4f { float x,y,z,w; }; }
typedef Math::Vector4f Vec4;
struct Vector3 {
    float x, y, z;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

struct __declspec(align(16)) AlignedVector {
    float x, y, z, w;
};

namespace SmartData {
class Attribute {
public:
    int pad[4];
    int Get();
};
}

class MovementParams {
public:
    int moverId;
};

class MovementPath {
public:
    char pad0[0x10];
    MovementParams* parameters;
};

class MovementController {
public:
    char pad0[0x80];
    Vector3 movementDirection;
    char pad1[0x100 - 0x8C];
    bool IsMoving();
};

class CCArea {
public:
    int NearestFree(const Vec4* pos, const Vec4* dir, float radius, MovementPath* path, int reachable, Vec4* out);
    int GetSafeLocation(const Vec4* position, float maxRadius, MovementPath* path, int reachable, Vec4* out, bool snap, int creatureCheck, float minRadius);
};

namespace Physics {
class PhysicsControllerCapsule {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void SetPosition(const Vec4* pos);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual float GetRadius();
    virtual void SetRadius(float v);
    virtual float GetHeight();
    virtual void SetHeight(float v);
};

}

class CCObject {
public:
    void RefreshGroundCache();
    void SetPosition(const Vec4*, bool);
};



class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual CCArea* GetArea();

    SmartData::Attribute attr4;      // 0x004
    char pad0[0x120 - 0x14];
    Vec4 position;                // 0x120
    char pad1[0x1c0 - 0x130];
    float groundHeight;              // 0x1c0
    char pad2[0x770 - 0x1C4];
    Physics::PhysicsControllerCapsule* physicsController;  // 0x770
    bool snappingToGround;           // 0x774
    char pad3[0x77C - 0x775];
    float controllerRadius;          // 0x77c
    float controllerHeight;          // 0x780
    float controllerCenterY;         // 0x784
    char pad4[0xa30 - 0x788];
    MovementController movementController;  // 0xa30

    bool ControllerOverlaps(void* position);
    MovementPath* Movement();
    void SetPosition(void* pos, bool force);
    void SnapToGround(bool skipOverlapTest);
};

__declspec(noinline) MovementPath* CCCreature::Movement() { return *(MovementPath**)((char*)this + 0xa40); }

// FUNCTION: 0x006B1790
void CCCreature::SnapToGround(bool skipOverlapTest)
{
    if (physicsController == 0) return;
    Vec4 p;
    p.x = position.x;
    p.y = position.y;
    p.z = position.z;
    ((CCObject*)this)->RefreshGroundCache();
    p.z = groundHeight;
    if (skipOverlapTest || ControllerOverlaps(&p)) {
        CCArea* area = GetArea();
        if (area != 0) {
            Vec4 q;
            q.x = p.x;
            q.y = p.y;
            q.z = p.z;
            Movement()->parameters->moverId = attr4.Get();
            int ok;
            if (movementController.IsMoving() == true) {
                AlignedVector tmp;
                Vector3* n = Vector3::Normalized((Vector3*)&tmp, &movementController.movementDirection);
                Vec4 d; float y,z;
                y = n->y * -1.0;
                z = n->z * -1.0;
                d.x = n->x * -1.0;
                d.y = y; d.z = z;
                ok = area->NearestFree(&q, &d, 1.0f, Movement(), 0, &p) != 0;
            } else {
                ok = area->GetSafeLocation(&q, 10.0f, Movement(), 0, &p, true, 0, 0.0f);
            }
            if (ok != 0) {
                snappingToGround = true;
                ((CCObject*)this)->SetPosition(&p, false);
                Physics::PhysicsControllerCapsule* ctrl = physicsController;
                snappingToGround = false;
                if (controllerRadius == -1.0f) {
                    controllerRadius = ctrl->GetRadius();
                    ctrl->SetRadius(0.01f);
                }
                if (controllerHeight == -1.0f) {
                    controllerHeight = ctrl->GetHeight();
                    ctrl->SetHeight(0.01f);
                }
            }
        }
    }
    p.z = controllerCenterY + p.z;
    physicsController->SetPosition(&p);
}




