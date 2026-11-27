// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <wchar.h>
#include "gfx/GStd.h"

// Case-insensitive C string comparison wrapper forwarding to _stricmp.
// FUNCTION: 0x0090B0D0 gfc_sprintf
extern size_t (*const GStdFormatString)(char *, size_t, const char *,
                                        ...) = &gfc_sprintf;

// FUNCTION: 0x0091F890
int gfc_stricmp(const char *dest, const char *src) {
  return _stricmp(dest, src);
}

// From src/ThirdParty_Scaleform/0x0091F8A0_gfc_wcslen.cpp
// FUNCTION: 0x0091F8A0
UPInt gfc_wcslen(const wchar_t *text) { return wcslen(text); }
