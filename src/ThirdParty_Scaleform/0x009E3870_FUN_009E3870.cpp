// FUNCTION: 0x009E3870
float FUN_009E3870(const float* a, const float* b)
{
    float x = b[0] - a[0];
    float y = b[1] - a[1];
    return x * x + y * y;
}
