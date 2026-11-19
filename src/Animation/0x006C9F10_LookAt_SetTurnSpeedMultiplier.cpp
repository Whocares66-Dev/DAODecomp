struct PartConfig {
    char pad0[0x24];
    float minSpeed;
    float maxSpeed;
};

struct PartLookAtController {
    PartConfig* settings;
    float speedMultiplier;
    float minSpeed;
    float maxSpeed;
    float speed;
    char pad0[0x44 - 0x14];
    void Set(float m) {
        speedMultiplier = m;
        minSpeed = settings->minSpeed * m;
        maxSpeed = settings->maxSpeed * m;
        speed = -1.0f;
    }
};

struct LookAt {
    char pad0[0x14];
    PartLookAtController eyesController;
    PartLookAtController headController;
    PartLookAtController bodyController;

    void SetTurnSpeedMultiplier(float multiplier);
};

// FUNCTION: 0x006C9F10
void LookAt::SetTurnSpeedMultiplier(float multiplier)
{
    eyesController.Set(multiplier);
    headController.Set(multiplier);
    bodyController.Set(multiplier);
}
