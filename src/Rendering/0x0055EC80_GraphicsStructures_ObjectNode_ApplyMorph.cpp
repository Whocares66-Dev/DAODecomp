#include <xmmintrin.h>
#include <intrin.h>

namespace Stub {
struct Stub {
    void* GetAddress_0xC0();
};
}

struct Vector3 {
    void* CopyXYZ(void* src);
};

struct StringMap {
    void* FindOrDefault(void* key);
};

struct Blueprint {
    char pad0[4];
    float localRot[4];          // +0x04
    char pad1[0x20 - 0x14];
    __m128 translation;         // +0x20
};

class ObjectNode {
public:
    char pad0[0xe0];
    float localRotation[4];     // +0xE0
    char pad1[0x100 - 0xf0];
    __m128 restTranslation;     // +0x100
    char pad2[0x174 - 0x110];
    Blueprint* blueprint;       // +0x174
    bool ApplyMorph(void* morph, int arg2, int mode);
};

struct MorphTmp {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x0055EC80
bool ObjectNode::ApplyMorph(void* morph, int arg2, int mode)
{
    Blueprint* volatile* vbp = (Blueprint* volatile*)&blueprint;
    restTranslation = (*vbp)->translation;
    Blueprint* bq = *vbp;
    localRotation[0] = bq->localRot[0];
    localRotation[1] = bq->localRot[1];
    localRotation[2] = bq->localRot[2];
    localRotation[3] = bq->localRot[3];

    void* p = ((Stub::Stub*)bq)->GetAddress_0xC0();
    p = ((StringMap*)((char*)morph + 0x24))->FindOrDefault(p);

    int m = mode;
    if (m < 0) {
        return true;
    }
    if (m > 1) {
        return true;
    }
    __declspec(align(16)) MorphTmp tmp;
    ((Vector3*)&tmp)->CopyXYZ((char*)p + 4);
    restTranslation = _mm_add_ps(restTranslation, *(__m128*)&tmp);
    return true;
}
