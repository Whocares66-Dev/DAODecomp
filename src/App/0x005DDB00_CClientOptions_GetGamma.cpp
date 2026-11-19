// Candidate for 0x005DDB00 CClientOptions::GetGamma. Check: python tools/daocheck.py <this file>

class Stub {
public:
    float GetFloat_0xC();
};

class CClientOptions {
public:
    char pad0[0x490];
    Stub field_490;
    float GetGamma();
};

// FUNCTION: 0x005DDB00
float CClientOptions::GetGamma()
{
    double d = field_490.GetFloat_0xC();
    if (d < 0.5) {
        d = field_490.GetFloat_0xC();
        return (float)(d + 0.5);
    }
    d = field_490.GetFloat_0xC();
    return (float)((d - 0.5) * 4.0 + 1.0);
}
