namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace Physics {
class PhysicsObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40(const void* orientation, void* lastOrientation);
};
}

namespace GraphicsStructures {
class Object {
public:
    void SetOrientation(const Math::Vector4f* orientation);
private:
    char pad0[0xE4];
    bool placeChanged;
    bool transformsPending;
    char pad1[0x118 - 0xE6];
    Math::Vector4f orientation;
    Math::Vector4f lastOrientation;
    char pad2[0x1B4 - 0x138];
    Physics::PhysicsObject* physicsObject;
};
}

// FUNCTION: 0x005435D0
void GraphicsStructures::Object::SetOrientation(const Math::Vector4f* orientation)
{
    float* dst = &this->orientation.x;
    dst[0] = orientation->x;
    dst[1] = orientation->y;
    dst[2] = orientation->z;
    dst[3] = orientation->w;
    placeChanged = true;
    transformsPending = true;
    Physics::PhysicsObject* po = physicsObject;
    if (po != 0) {
        po->vf40(orientation, &lastOrientation);
    }
    lastOrientation.x = this->orientation.x;
    lastOrientation.y = this->orientation.y;
    lastOrientation.z = this->orientation.z;
    lastOrientation.w = this->orientation.w;
}
