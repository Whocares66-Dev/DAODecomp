float FUN_008DA000(float* a, float* b);

// FUNCTION: 0x008DA2D0
void FUN_008DA2D0(float* out, float* a, float* b)
{
    float y = FUN_008DA000(a + 1, b + 1);
    float z = FUN_008DA000(a + 2, b + 2);
    float x = FUN_008DA000(a, b);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
