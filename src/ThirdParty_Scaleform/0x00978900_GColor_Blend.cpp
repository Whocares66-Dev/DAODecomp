class GColor {
public:
    union { unsigned int value; struct { unsigned char red, green, blue, alpha; }; };
    static GColor __stdcall Blend(GColor a, GColor b, float t);
};
__forceinline unsigned char blend(float a, float b, float t) { float v = a + t * (b-a); return (unsigned char)(int)(v + 0.5); }
// FUNCTION: 0x00978900
GColor __stdcall GColor::Blend(GColor a, GColor b, float t)
{
    GColor result;
    result.blue = blend((unsigned char)(a.value >> 16), (unsigned char)(b.value >> 16), t);
    result.green = blend((unsigned char)(a.value >> 8), (unsigned char)(b.value >> 8), t);
    result.red = blend((unsigned char)a.value, (unsigned char)b.value, t);
    result.alpha = blend((unsigned char)(a.value >> 24), (unsigned char)(b.value >> 24), t);
    return result;
}

