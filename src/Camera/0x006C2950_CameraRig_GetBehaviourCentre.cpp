#include <xmmintrin.h>

class CameraRig {
public:
    void* FindObject(unsigned int objectId);
    void* GetBehaviourCentre(float* out, void* record);
};

struct Record {
    char pad0[0x10];
    __m128 offset;
    char pad20[0x30];
    __m128 fallback;
    char pad60[0x30];
    unsigned int objectId;
};

struct Object {
    char pad0[0x120];
    __m128 centre;
};

// FUNCTION: 0x006C2950
void* CameraRig::GetBehaviourCentre(float* out, void* record)
{
    Record* r = (Record*)record;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    Object* object = (Object*)FindObject(r->objectId);
    if (object != 0) {
        *(__m128*)out = object->centre;
    } else {
        *(__m128*)out = r->fallback;
    }
    *(__m128*)out = _mm_add_ps(*(__m128*)out, r->offset);
    return out;
}
