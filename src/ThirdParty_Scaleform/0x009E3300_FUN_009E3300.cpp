// Copies the two float components to separate output locations.
// FUNCTION: 0x009E3300
void __stdcall FUN_009E3300(const float* src, float* x, float* y)
{
    *x = src[0];
    *y = src[1];
}
