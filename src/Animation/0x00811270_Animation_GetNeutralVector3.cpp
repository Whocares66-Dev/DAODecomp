// Candidate for 0x00811270 Animation::GetNeutralVector3. Check: python tools/daocheck.py <this file>

class Animation {
public:
    static float* GetNeutralVector3();
};

// FUNCTION: 0x00811270
float* Animation::GetNeutralVector3()
{
    static float s_zero[3];
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_zero[0] = 0.0f;
        s_zero[1] = 0.0f;
        s_zero[2] = 0.0f;
    }
    return s_zero;
}
