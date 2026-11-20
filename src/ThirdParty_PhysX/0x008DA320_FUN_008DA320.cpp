float FUN_008D9FD0(float* a, float* b);

// FUNCTION: 0x008DA320
void FUN_008DA320(float* out, float* a, float* b)
{
    float y = FUN_008D9FD0(a + 1, b + 1);
    float z = FUN_008D9FD0(a + 2, b + 2);
    float x = FUN_008D9FD0(a, b);
    out[0] = x;
    out[1] = y;
    out[2] = z;
}
