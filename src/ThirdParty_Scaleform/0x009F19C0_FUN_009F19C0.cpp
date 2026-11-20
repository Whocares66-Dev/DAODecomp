// Projects point c onto segment a-b and returns the parameter t along it (0 if degenerate).
// FUNCTION: 0x009F19C0
float FUN_009F19C0(const float* pa, const float* pb, const float* pc)
{
    float ax = pa[0];
    float ay = pa[1];
    float dx = pb[0] - ax;
    float dy = pb[1] - ay;
    float t;
    if (dx == 0.0f && dy == 0.0f)
        t = 0.0f;
    else
        t = ((pc[0] - ax) * dx + (pc[1] - ay) * dy) / (dx * dx + dy * dy);
    return t;
}
