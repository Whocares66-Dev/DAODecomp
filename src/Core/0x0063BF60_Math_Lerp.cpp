namespace Math {
float __stdcall Lerp(float a, float b, float t);
}

// FUNCTION: 0x0063BF60
float __stdcall Math::Lerp(float a, float b, float t)
{
    return b + a * (t - b);
}
