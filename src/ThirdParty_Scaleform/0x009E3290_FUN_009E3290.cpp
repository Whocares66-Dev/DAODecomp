// Converts two signed 16-bit coordinates to floats.
// FUNCTION: 0x009E3290
void __stdcall FUN_009E3290(const short* input, float* x, float* y)
{
    *x = (float)input[0];
    *y = (float)input[1];
}
