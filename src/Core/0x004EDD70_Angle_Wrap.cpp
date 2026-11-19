struct Angle {
    static float Wrap(float angle, float lo, float hi);
};

// FUNCTION: 0x004EDD70
float Angle::Wrap(float angle, float lo, float hi)
{
    float a = angle;
    while (a < lo) {
        a = (float)(a + 360.0);
    }
    while (hi < a) {
        a = (float)(a - 360.0);
    }
    return a;
}
