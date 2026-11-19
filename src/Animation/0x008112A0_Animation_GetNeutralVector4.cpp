// Candidate for 0x008112A0 Animation::GetNeutralVector4. Check: python tools/daocheck.py <this file>

class Vector4 {
public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    ~Vector4() {}
    float x, y, z, w;
};

class Animation {
public:
    static float* GetNeutralVector4();
};

// FUNCTION: 0x008112A0
float* Animation::GetNeutralVector4()
{
    static Vector4 s_zero;
    return (float*)&s_zero;
}
