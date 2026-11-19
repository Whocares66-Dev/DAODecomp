// Candidate for 0x007CACE0 MeleeRing::ClampRadius.

class MeleeRing {
public:
    char pad0[0x10];
    float radius;
    void ClampRadius();
};

// FUNCTION: 0x007CACE0
void MeleeRing::ClampRadius()
{
    if (radius < 0.000001f)
        radius = 0.000001f;
}
