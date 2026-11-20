#include <stddef.h>
struct Stub;
float FUN_00915B20(float);
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
void FUN_00910540(Stub*, const char*, ...);
// Formats four rectangle coordinates and sends the resulting message.
// FUNCTION: 0x00916750
void __fastcall FUN_00916750(Stub* output, void*, const float* rect)
{
    char buffer[512];
    FUN_0090B0D0(buffer, 512, "xmin = %g, ymin = %g, xmax = %g, ymax = %g\n", FUN_00915B20(rect[0]), FUN_00915B20(rect[1]), FUN_00915B20(rect[2]), FUN_00915B20(rect[3]));
    FUN_00910540(output, buffer);
}
