namespace Math {
struct Vector4f {
    float x, y, z;
    float w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace GraphicsStructures {
class MeshParticle {
public:
    MeshParticle();

    Math::Vector4f position;      // +0x00
    Math::Vector4f velocity;      // +0x10
    float age;                    // +0x20
    float inverseLife;            // +0x24
    float scale;                  // +0x28
    float rotationSpeed;          // +0x2C
    float flipbookPosition;       // +0x30
    int pad0[3];                  // +0x34
    Math::Vector4f spinAxis;      // +0x40
    float spinAngle;              // +0x50
    bool movementSpreadDisabled;  // +0x54
    int pad1[2];                  // +0x58
};
}

// FUNCTION: 0x005AC5A0
GraphicsStructures::MeshParticle::MeshParticle()
    : age(0.0f), inverseLife(0.0f), scale(0.0f), rotationSpeed(0.0f), flipbookPosition(0.0f)
{
    spinAngle = 0.0f;
    movementSpreadDisabled = false;
}
