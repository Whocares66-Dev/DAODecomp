struct Angle {
    static float Wrap(float angle, float lo, float hi);
};

class MeleeRing {
public:
    void WrapAngle(void* degrees);
};

// FUNCTION: 0x007CAD20
void MeleeRing::WrapAngle(void* degrees)
{
    *(float*)degrees = Angle::Wrap(*(float*)degrees, 0.0f, 360.0f);
}
