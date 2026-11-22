#include <math.h>

struct Inner {
    char pad0[0x128];
    float h;
};

struct Obj {
    Inner* inner;
};

extern Obj* DAT_00C37A84;

extern "C" void __cdecl _invalid_parameter_noinfo();
struct ObjList {
    int unk0;
    Obj** first;
    Obj** last;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline Obj*& checked(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline Obj*& operator[](unsigned i) {
        if (i < size()) return checked(i);
        return DAT_00C37A84;
    }
};

class CameraControllerExplore {
public:
    virtual void vf0();
    char pad0[0xe8 - 4];
    volatile float partyHeight;
    static float g_farDistance;
    static float s_tacticalPitchDegrees;
    void EaseTacticalHeight(float dt, ObjList* list);
};

static __forceinline float Max(float a, float b)
{
    return a > b ? a : b;
}

// FUNCTION: 0x00770030
void CameraControllerExplore::EaseTacticalHeight(float dt, ObjList* list)
{
    static float s_tacticalHeightKeepFraction;
    static float s_tacticalHeightEaseSeconds;
    unsigned count = list->size();
    if (count != 0) {
        float sum = (*list)[0]->inner->h;
        float maxh = sum;
        for (unsigned i = 1; i < count; ++i) {
            Obj* obj = (*list)[i];
            sum += obj->inner->h;
            Inner* in = obj->inner;
            if (in->h > maxh) maxh = in->h;
        }
        sum = sum / (float)count;
        float ct = (float)cos((double)(float)(s_tacticalPitchDegrees * 0.017453279346227646));
        float x = ct * g_farDistance;
        float f4 = x - s_tacticalHeightKeepFraction * x > 0.0f ? x - s_tacticalHeightKeepFraction * x : 0.0f;
        float m = Max(sum, maxh - f4);
        float diff = fabsf(m - partyHeight);
        float secs = Max(s_tacticalHeightEaseSeconds, 1e-6f);
        float rate = diff / secs;
        if (diff < 1e-6f) {
            partyHeight = m;
            return;
        }
        float step = rate * dt < diff ? rate * dt : diff;
        if (m < partyHeight) {
            step = (float)(step * -1.0);
        }
        partyHeight = partyHeight + step;
    }
}
