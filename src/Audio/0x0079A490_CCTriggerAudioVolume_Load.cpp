#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

class CCTrigger {
public:
    int Load(void* gff, void* gffStruct, int mode);
};

__declspec(align(16)) struct Vec4A {
    float x, y, z, w;
};

__forceinline float VecLen(const Vec4A& v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

__forceinline float VecLenM(__m128 v)
{
    Vec4A t;
    *(__m128*)&t = v;
    return (float)sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

class CCTriggerAudioVolume : public CCTrigger {
public:
    int Load(void* gff, void* gffStruct, int mode);
    int pad0[0x120 / 4];
    __m128 unk120;
    int pad1[(0x48c - 0x130) / 4];
    int unk48c;
    Vec4A* unk490;
    int pad2[(0x530 - 0x494) / 4];
    float unk530;
    float unk534;
};

// FUNCTION: 0x0079A490
int CCTriggerAudioVolume::Load(void* gff, void* gffStruct, int mode)
{
    int r = CCTrigger::Load(gff, gffStruct, mode);
    if (r == 1) {
        Vec4A* p = unk490;
        if (p != 0) {
            unk530 = 0.0f;
            int i = 0;
            if (unk48c > 0) {
                do {
                    __m128 a = unk120;
                    Vec4A diff;
                    *(__m128*)&diff = _mm_sub_ps(a, *(__m128*)p);
                    Vec4A copy;
                    _mm_store_ps(&copy.x, *(__m128*)&diff);
                    double cur = unk530;
                    float len = VecLen(diff);
                    float res = (cur > (double)len) ? unk530 : VecLenM(*(__m128*)&copy);
                    i = i + 1;
                    p = p + 1;
                    unk530 = res;
                    _WriteBarrier();
                } while (i < unk48c);
            }
        }
    }
    unk530 = unk534 + unk530;
    return r;
}

