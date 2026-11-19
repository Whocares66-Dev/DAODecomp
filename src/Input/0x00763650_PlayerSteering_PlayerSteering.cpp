// Candidate for 0x00763650 PlayerSteering::PlayerSteering.

class CCCreature;

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
}

class PlayerSteering {
public:
    void* creature;
    int pad4[(0x10 - 4) / 4];
    Math::Vector4f direction;
    float magnitude;
    unsigned char reverse;
    unsigned char changed;
    unsigned char pad26[2];
    float unk28;
    int pad2C;
    float cameraYaw;
    float heading;
    float facing;
    unsigned char unk3C;
    unsigned char unk3D;
    unsigned char cameraTurning;
    unsigned char pad3F;
    Math::Vector4f lastMovePoint;
    unsigned int lastMoveTick;

    PlayerSteering(void* c);
};

// FUNCTION: 0x00763650
PlayerSteering::PlayerSteering(void* c) : creature(c), direction(), magnitude(0.0f), reverse(0), changed(0), unk28(0.0f), unk3C(0), cameraYaw(0.0f), unk3D(1), heading(0.0f), cameraTurning(0), facing(0.0f), lastMovePoint(), lastMoveTick(0)
{
}
