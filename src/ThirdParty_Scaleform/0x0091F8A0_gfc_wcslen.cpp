// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <wchar.h>
#include "GStd.h"

// Characters before the terminator of a wide string.
// FUNCTION: 0x0091F8A0
UPInt gfc_wcslen(const wchar_t* text)
{
    return wcslen(text);
}
