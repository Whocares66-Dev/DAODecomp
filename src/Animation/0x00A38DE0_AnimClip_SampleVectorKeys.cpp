struct __declspec(align(16)) V3 {
    float x, y, z;
};

class AnimClip {
public:
    static void* NextVectorKey(void* key);
    static void CopyVectorKeyValue(float* out, const void* key);
    static void __cdecl InterpolateVectorKeys(float* out, float t0, float t1, float x, float* v0, float* v1);
    static float* __cdecl SampleVectorKeys(float* __restrict out, void* keys, unsigned int count, float time);
};

// stand-ins with bodies: VC8 then knows which registers they leave alone (ecx, edx)
__declspec(noinline) void* AnimClip::NextVectorKey(void* key)
{
    return (void*)((int)key + 0x10);
}

__declspec(noinline) void AnimClip::CopyVectorKeyValue(float* out, const void* key)
{
    const float* k = (const float*)key;
    out[0] = k[1];
    out[1] = k[2];
    out[2] = k[3];
}

// FUNCTION: 0x00A38DE0
float* __cdecl AnimClip::SampleVectorKeys(float* __restrict out, void* keys, unsigned int count, float time)
{
    void* cur = keys;
    if (!(time < *(float*)cur) && count != 1) {
        void* next = NextVectorKey(cur);
        unsigned int i = 1;
        while (i < count) {
            if (*(float*)next > time) {
                V3 a;
                V3 b;
                CopyVectorKeyValue((float*)&a, cur);
                CopyVectorKeyValue((float*)&b, next);
                InterpolateVectorKeys(out, *(float*)cur, *(float*)next, time, (float*)&a, (float*)&b);
                return out;
            }
            cur = next;
            next = NextVectorKey(next);
            ++i;
        }
        CopyVectorKeyValue(out, cur);
        return out;
    }
    CopyVectorKeyValue(out, cur);
    return out;
}
