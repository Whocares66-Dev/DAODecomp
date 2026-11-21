struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

class MovementController {
public:
    char pad0[0xb0];
    Vector4f groundNormal;
    char pad1[0xd8 - 0xc0];
    float slopeFactor;
    char pad2[0xf0 - 0xdc];
    int state;
    char pad3[0xf9 - 0xf4];
    bool combatSpeed;
    float SlopeFactor(float speed, float* dir);
};

extern const double DAT_00b596d8;

// FUNCTION: 0x00A63450
float MovementController::SlopeFactor(float speed, float* dir)
{
    slopeFactor = 1.0f;
    if (state == 2 && !combatSpeed) {
        float d = groundNormal.y * dir[1] + groundNormal.x * dir[0] + groundNormal.z * dir[2];
        float fVar1 = -d * DAT_00b596d8;
        if (fVar1 > 0.0) { double t = 1.0f - fVar1; slopeFactor = t > 0.0 ? t : 0.0; }
    }
    return speed * slopeFactor;
}
