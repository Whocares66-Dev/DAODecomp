// Candidate for 0x00A38BB0 AnimClip::CopyRotationKeyValue.

class AnimClip {
public:
    static float* CopyRotationKeyValue(float* out, const void* key);
};

// FUNCTION: 0x00A38BB0
float* AnimClip::CopyRotationKeyValue(float* __restrict out, const void* key)
{
    const float* k = (const float*)key;
    out[0] = k[1];
    out[1] = k[2];
    out[2] = k[3];
    out[3] = k[4];
    return out;
}
