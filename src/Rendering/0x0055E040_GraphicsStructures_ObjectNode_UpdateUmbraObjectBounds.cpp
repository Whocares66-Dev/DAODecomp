namespace Umbra {
class Object {
public:
    void set(int flag, bool value);
    void setObjectToCellMatrix(const float* matrix16);
};
}

namespace Math {
class Matrix4x4f {
public:
    static void __cdecl FromScale(float* out, float* scale);
};
}

namespace GraphicsStructures {
struct BoundSphere {
    char pad0[0x10];
    float tx;
    float ty;
    float tz;
    char pad1[0x20 - 0x1c];
    float radius;
};

__declspec(align(16)) struct Mat16 {
    float m[16];
};

struct Vec3f {
    float x;
    float y;
    float z;
};

class ObjectNode {
public:
    char pad0[0x164];
    BoundSphere* boundSphere;
    void UpdateUmbraObjectBounds(void** umbraObjectRef);
};
}

// FUNCTION: 0x0055E040
void GraphicsStructures::ObjectNode::UpdateUmbraObjectBounds(void** umbraObjectRef)
{
    if (umbraObjectRef != 0 && boundSphere != 0) {
        Umbra::Object* obj = (Umbra::Object*)*umbraObjectRef;
        if (obj != 0) {
            obj->set(7, false);
            BoundSphere* s = boundSphere;
            float scale = s->radius;
            if (scale > 0.0f) {
                float sv[4];
                sv[0] = scale;
                sv[1] = scale;
                sv[2] = scale;
                Mat16 local90;
                Math::Matrix4x4f::FromScale(local90.m, sv);
                local90.m[12] = s->tx;
                local90.m[13] = s->ty;
                local90.m[14] = s->tz;
                Mat16 local50 = local90;
                obj->setObjectToCellMatrix(local50.m);
                return;
            }
        }
    }
}
