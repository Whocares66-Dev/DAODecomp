#include <xmmintrin.h>
#include <math.h>

__declspec(align(16)) struct Vec4f { float x, y, z, w; };

struct Vector3 { float x, y, z; };

class CDataArrays {
public:
    Vector3 *GetVector(unsigned int index);
};

class MovementController {
public:
    float StopClipTravelLeft();
};

class SubActions {
public:
    static bool WithinBand(const Vec4f* a, const Vec4f* b, float p3, float p4);
};

extern float DAT_00b21168;
extern float DAT_00c0f6bc;
extern float DAT_00c0f6c0;

class CSSubActionHandler {
public:
    static bool __stdcall ApproachGoalMoved(void *creature, void *subAction, void *controller);
};

// FUNCTION: 0x007A50F0
bool __stdcall CSSubActionHandler::ApproachGoalMoved(void *creature, void *subAction, void *controller)
{
    Vector3 *v = ((CDataArrays *)subAction)->GetVector(3);
    Vec4f local;
    Vec4f *pos = (Vec4f *)((char *)creature + 0x120);
    __m128 cur = _mm_load_ps((const float *)pos);
    local.x = v->x;
    local.y = v->y;
    local.z = v->z;
    Vec4f d;
    _mm_store_ps((float *)&d, _mm_sub_ps(cur, _mm_load_ps((const float *)&local)));
    float zero = 0.0f;
    float sum = d.x * d.x + d.y * d.y + zero * zero;
    float dist = (float)sqrt((double)sum);
    float stop = ((MovementController *)controller)->StopClipTravelLeft();
    float diff = dist - stop;
    if (DAT_00b21168 < diff) {
        float tol = 0.0f;
        if (DAT_00c0f6bc < diff) {
            tol = DAT_00c0f6c0;
        }
        bool ok = SubActions::WithinBand((const Vec4f *)&local, (const Vec4f *)((CDataArrays *)subAction)->GetVector(0), tol, 0.0f);
        if (!ok) {
            return true;
        }
    }
    return false;
}
