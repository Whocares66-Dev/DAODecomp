#include <math.h>

namespace GraphicsStructures {
class ClothWindChannel {
public:
    void Advance(float dt, float response, float limit);
    float target;
    float value;
    float lastStep;
    float lastDt;
};
}

// FUNCTION: 0x00586270
void GraphicsStructures::ClothWindChannel::Advance(float dt, float response, float limit)
{
    static const float s_maxTimeStep = 0.05f;
    if (dt > 0.05000000074505806) {
        dt = s_maxTimeStep;
    }
    float fVar2 = (this->target - this->value) * (dt * response);
    if (limit != 0.0f) {
        if (fabsf(fVar2) > fabsf(this->lastStep)) {
            if (dt > 0.0f && this->lastDt > 0.0f) {
                float q = fVar2 / dt;
                if (q < -limit) {
                    q = -limit;
                }
                if (q > limit) q = limit;
                fVar2 = q * dt;
            }
        }
        this->lastStep = fVar2;
        this->lastDt = dt;
    }
    this->value = fVar2 + this->value;
}
