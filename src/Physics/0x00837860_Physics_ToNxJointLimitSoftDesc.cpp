// FUNCTION: 0x00837860
void* __cdecl Physics_ToNxJointLimitSoftDesc(void* out, void* in)
{
    float* __restrict d = (float*)out;
    const float* __restrict s = (const float*)in;
    d[0] = s[0];
    d[1] = s[1];
    d[3] = s[3];
    d[2] = s[2];
    return out;
}
