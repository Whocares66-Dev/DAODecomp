// Candidate for 0x0063BF80 Math::InverseLerp. Check: python tools/daocheck.py <this file>

class Math {
public:
    static float __stdcall InverseLerp(float a, float b, float c);
};

// FUNCTION: 0x0063BF80
float __stdcall Math::InverseLerp(float a, float b, float c)
{
    return (a - b) / (c - b);
}
