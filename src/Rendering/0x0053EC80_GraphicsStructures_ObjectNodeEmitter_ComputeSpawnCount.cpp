#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "dao_x87.h"

namespace Math {
float __cdecl FastSqrt(float x);
}
extern const double DAT_00ADE210;
float __cdecl RandomUnitFloat();
float __cdecl RandomSignedUnitFloat();

// FUNCTION: 0x0053EC80
int GraphicsStructures::ObjectNodeEmitter::ComputeSpawnCount(const float* movement, float dt)
{
    int count = 0;
    if (dt < DAT_00ADE210) {
        dt = 0.0f;
    }
    if (unk414 == 0) {
        if (params.unk0C > 0.0f) {
            if ((emitterBlueprint->flags130 & 4) != 0) {
                const float distanceSquared = movement[0] * movement[0] +
                                              movement[1] * movement[1] +
                                              movement[2] * movement[2];
                params.unk68 = Math::FastSqrt(distanceSquared) + params.unk68;
                float rate = RandomSignedUnitFloat() * params.unk10 + params.unk0C;
                if (rate > 0.0f) {
                    count = DAO_FloatToInt((*(volatile float*)&params.unk68) * rate);
                    params.unk68 -= (unsigned)count / rate;
                }
            } else {
                if (params.unk10 != 0.0f) {
                    float expected = (RandomSignedUnitFloat() * params.unk10 + params.unk0C) * dt;
                    if (expected < 1.0f) {
                        count = RandomUnitFloat() <= expected ? 1 : 0;
                    } else {
                        count = DAO_FloatToInt(expected);
                    }
                } else {
                    params.unk68 = (*(volatile float*)&params.unk68) + dt;
                    count = DAO_FloatToInt(params.unk68 * params.unk0C);
                    if ((unsigned)count > 0) {
                        params.unk68 = 0.0f;
                    }
                }
            }
        } else {
            params.unk68 = 0.0f;
        }
    } else if (unk414 == 1 && b410) {
        count = DAO_FloatToInt(RandomSignedUnitFloat() * params.unk10 + params.unk0C);
        b410 = false;
    }
    return count;
}
