#include <math.h>
// Clamps the first two coordinates to the signed 16-bit range.
// FUNCTION: 0x009D0750
void __stdcall FUN_009D0750(float *p, int unused1, int unused2)
{
    if (fabs(*p) > 32767.0) *p = *p > 32767.0f ? 32767.0f : -32768.0f;
    if (fabs(p[1]) > 32767.0) p[1] = p[1] > 32767.0f ? 32767.0f : -32768.0f;
}
