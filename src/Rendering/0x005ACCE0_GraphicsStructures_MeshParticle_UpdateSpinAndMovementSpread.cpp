namespace GraphicsStructures {
class MeshParticle {
public:
    void UpdateSpinAndMovementSpread(void* emitter, void* params, float dt);
    void ApplyMovementSpread(void* props, void* other, float dt);
    static const float s_twoPi;

    int pad0[0xb];                // +0x00
    float rotationSpeed;          // +0x2C
    int pad1[8];                  // +0x30
    float spinAngle;              // +0x50
    bool movementSpreadDisabled;  // +0x54
    int pad2[2];                  // +0x58
};
}

// FUNCTION: 0x005ACCE0
void GraphicsStructures::MeshParticle::UpdateSpinAndMovementSpread(void* emitter, void* params, float dt)
{
    if (!movementSpreadDisabled) {
        if (*(float*)((char*)params + 0x44) != 0.0f || *(float*)((char*)params + 0x48) != 0.0f) {
            ApplyMovementSpread(params, emitter, dt);
        }
    }
    float* fp = (float*)params;
    if (fp[0x34 / 4] != 0.0f) {
        rotationSpeed = rotationSpeed + fp[0x34 / 4] * dt;
    }
    spinAngle = dt * rotationSpeed * s_twoPi + spinAngle;
}
