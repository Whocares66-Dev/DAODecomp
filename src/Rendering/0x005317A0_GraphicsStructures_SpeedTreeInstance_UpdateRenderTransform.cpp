namespace Math {
struct Vector4f {
    float x, y, z, w;
};
struct __declspec(align(16)) Matrix4x4f {
    float m[16];
    static void __cdecl FromQuaternionTranslation(Matrix4x4f* out, void* quat, Vector4f* pos);
};
}

struct __declspec(align(16)) Quaternion {
    float x, y, z, w;
    static void __cdecl FromYawPitchRoll(void* out, float x, float y, float z);
};

struct PhysicsActor {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3(void* matrix);
};

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[3];
    int serial;
    int pad1[4];
    Math::Vector4f position;
    int pad2[0xC];
    float yaw;
    int pad3[0x20];
    PhysicsActor* physicsActor;
    void UpdateBoundingSphere();
    void UpdateRenderTransform();
};
}

// FUNCTION: 0x005317A0
void GraphicsStructures::SpeedTreeInstance::UpdateRenderTransform()
{
    UpdateBoundingSphere();
    if (physicsActor != 0) {
        Math::Matrix4x4f m;
        Quaternion q;
        Quaternion::FromYawPitchRoll(&q, 0.0f, 0.0f, yaw);
        Math::Matrix4x4f::FromQuaternionTranslation(&m, &q, &position);
        physicsActor->Slot3(&m);
    }
}
