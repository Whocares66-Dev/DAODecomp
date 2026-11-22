#include "GColor.h"  // verified class header (tools/adopt.py)

void FUN_00910540(void* self, const char* text);
// Formats a color and forwards its text to the output object.
// FUNCTION: 0x00916700
void __fastcall FUN_00916700(void* self, void*, GColor color) {
    char buffer[512];
    color.Format(buffer);
    FUN_00910540(self, buffer);
}
