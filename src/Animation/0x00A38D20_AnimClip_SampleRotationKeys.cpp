struct Key4 {
    float x, y, z, w;
};

class AnimClip {
public:
    static void* NextRotationKey(void* key);
    static float* CopyRotationKeyValue(float* __restrict out, const void* key);
    static float* __cdecl InterpolateRotationKeys(float* out, float t0, float t1, float x, float* q0, float* q1);
    static float* __cdecl SampleRotationKeys(float* out, void* keys, unsigned int count, float time);
};

// callee bodies (matched in their own files), defined here only so the compiler knows what they clobber
__declspec(noinline) void* AnimClip::NextRotationKey(void* key)
{
    return (void*)((int)key + 0x14);
}

__declspec(noinline) float* AnimClip::CopyRotationKeyValue(float* __restrict out, const void* key)
{
    const float* k = (const float*)key;
    out[0] = k[1];
    out[1] = k[2];
    out[2] = k[3];
    out[3] = k[4];
    return out;
}

// FUNCTION: 0x00A38D20
float* __cdecl AnimClip::SampleRotationKeys(float* out, void* keys, unsigned int count, float time)
{
    void* prev = keys;
    if (!(time < *(float*)keys) && count != 1) {
        void* cur = NextRotationKey(keys);
        unsigned int i = 1;
        if (1 < count) {
            do {
                if (*(float*)cur > time) {
                    Key4 local_20;
                    Key4 local_10;
                    CopyRotationKeyValue((float*)&local_20, prev);
                    CopyRotationKeyValue((float*)&local_10, cur);
                    InterpolateRotationKeys(out, *(float*)prev, *(float*)cur, time, (float*)&local_20, (float*)&local_10);
                    return out;
                }
                prev = cur;
                cur = NextRotationKey(cur);
                i++;
            } while (i < count);
        }
    }
    CopyRotationKeyValue(out, prev);
    return out;
}
