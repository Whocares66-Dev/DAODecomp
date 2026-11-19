namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace GraphicsStructures {
class SpriteParticle {
public:
    SpriteParticle();
    Math::Vector4f position;
    Math::Vector4f velocity;
    float age;
    float inverseLife;
    float scale;
    float rotationSpeed;
    float flipbookPosition;
    char pad34[0x0C];
    Math::Vector4f axisA;
    Math::Vector4f axisB;
    Math::Vector4f normal;
    float roll;
    bool movementSpreadDisabled;
    bool touchedWorld;
};
}

// FUNCTION: 0x0057BD40
GraphicsStructures::SpriteParticle::SpriteParticle()
    : age(0.0f), inverseLife(0.0f), scale(0.0f), rotationSpeed(0.0f), flipbookPosition(0.0f), roll(0.0f)
{
    movementSpreadDisabled = false;
    touchedWorld = false;
}
