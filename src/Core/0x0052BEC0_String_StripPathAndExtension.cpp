#include <windows.h>
#include "ECBase/ECString.h"

// FUNCTION: 0x0052BEC0
void __cdecl StripPathAndExtension(ECBase::ECString* s)
{
    unsigned int dot = s->rfind(L'.');
    if ((int)dot > 0) {
        *s = s->CheckedSubstring(0, dot);
    }
    int slash = (int)s->rfind(L'\\') + 1;
    if (slash > 0) {
        *s = s->CheckedSubstring((unsigned int)slash, 0xffffffff);
    }
}
