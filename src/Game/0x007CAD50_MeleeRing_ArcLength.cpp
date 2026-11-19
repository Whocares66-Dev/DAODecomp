// Candidate for 0x007CAD50 MeleeRing::ArcLength.

class MeleeRing {
public:
    static float __stdcall ArcLength(float start, float end);
};

// FUNCTION: 0x007CAD50
float __stdcall MeleeRing::ArcLength(float start, float end)
{
    float d = end - start;
    if (end < start)
        d = (360.0 - start) + end;
    return d;
}
