#include <xmmintrin.h>

class GdaTables {
public:
    static bool ComputeSyncPlacement(int table, int row, float* partnerPos, float* partnerOrient, float* outPos, float* outFacing);
    static bool GetSyncPlacement(int table, int row, float* percentage, float* angleAttack, float* angleTarget, float* distance);
};

struct Vector3 { float x, y, z; };
class Quaternion {
public:
    float x, y, z, w;
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

// FUNCTION: 0x005CA860
bool __cdecl GdaTables::ComputeSyncPlacement(int table, int row, float* partnerPos, float* partnerOrient, float* outPos, float* outFacing)
{
    float* facing = outFacing;
    struct { float distance, angleTarget, angleAttack; } values;


    bool ok;
    {
    float percentage;
    ok = GdaTables::GetSyncPlacement(table, row, &percentage, &values.angleAttack, &values.angleTarget, &values.distance);
    }
    if (ok) {
        __declspec(align(16)) float off[4];
        __declspec(align(16)) float rv[4];
        

        __declspec(align(16)) Quaternion q = Quaternion::FromYawPitchRoll(-values.angleTarget, 0.0f, 0.0f);
        Quaternion::RotateVector((Vector3*)rv, &q, (Vector3*)partnerOrient);
        off[0] = values.distance * rv[0];
        off[1] = rv[1] * values.distance;
        off[2] = rv[2] * values.distance;
        *(__m128*)outPos = _mm_add_ps(*(__m128*)partnerPos, *(__m128*)off);
        __declspec(align(16)) float res[4];
        *(__m128*)facing = *(__m128*)Quaternion::RotateVector((Vector3*)res, &(Quaternion::FromYawPitchRoll((float)(180.0 - values.angleAttack), 0.0f, 0.0f)), (Vector3*)partnerOrient);
    }
    return ok;
}






