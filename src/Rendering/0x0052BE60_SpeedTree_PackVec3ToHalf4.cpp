namespace Math {
void __cdecl FloatsToHalfFloats(unsigned short* dest, const float* source, unsigned int count);
}

struct PackedVec4f {
    float x;
    float y;
    float z;
    float w;
};

namespace SpeedTree {
// FUNCTION: 0x0052BE60
void __cdecl PackVec3ToHalf4(void* dst, void* src, int count)
{
    if (count > 0) {
        do {
            PackedVec4f v;
            v.x = ((float*)src)[0];
            v.y = ((float*)src)[1];
            v.z = ((float*)src)[2];
            v.w = 1.0f;
            Math::FloatsToHalfFloats((unsigned short*)dst, (float*)&v, 4);
            dst = (char*)dst + 8;
            src = (char*)src + 12;
        } while (--count != 0);
    }
}
}
