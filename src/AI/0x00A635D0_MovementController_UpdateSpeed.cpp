#include "Math/Vector4f.h"
// Candidate for 0x00A635D0 MovementController::UpdateSpeed.

#include <xmmintrin.h>
#include "MovementAnimController.h"  // verified class header (tools/adopt.py)

using Math::Vector4f;


class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad2[0x80 - 0x75];
    __m128 movementDirection;
    Vector4f desiredFacing;
    char pad3[0xe0 - 0xa0];
    float speed;
    float targetSpeed;
    float GetSpeed();
    void UpdateSpeed(int dt, int unused);
};

__forceinline float DotPair(const Vector4f* a, const Vector4f* b)
{
    float x = b->x;
    return a->y * b->y + x * a->x + a->z * b->z;
}

inline double Min(double a, double b) { return a > b ? b : a; }
inline double Max(double a, double b) { return a < b ? b : a; }

// FUNCTION: 0x00A635D0
void MovementController::UpdateSpeed(int dt, int unused)
{
    float step = (float)(dt * 0.0010000000474974513);
    float target = GetSpeed();
    targetSpeed = target;
    if (visible && 4 == animationController->data.mode) {
        speed = target;
    } else if (target > speed) {
        double tmp4827 = speed + 8.0 * step; speed = (float)Min(tmp4827, (double)target);
    } else {
        
        const Vector4f * tmp4837 = (const Vector4f*)&movementDirection; if ((DotPair(&desiredFacing, tmp4837)) < 0.0f) {
            speed = target;
        } else {
            double tmp4804 = speed - 8.0 * step; double tmp4734 = (double)target; speed = (float)Max(tmp4804, tmp4734);
        }
    }
}
