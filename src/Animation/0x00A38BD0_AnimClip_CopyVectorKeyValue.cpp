struct V3 {
    float x, y, z;
};

class AnimClip {
public:
    static V3 CopyVectorKeyValue(const void* key);
};

// FUNCTION: 0x00A38BD0
V3 AnimClip::CopyVectorKeyValue(const void* key)
{
    const float* k = (const float*)key;
    V3 r;
    r.x = k[1];
    r.y = k[2];
    r.z = k[3];
    return r;
}
