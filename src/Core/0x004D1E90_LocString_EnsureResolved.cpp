#include <LocString.h>

// FUNCTION: 0x004D1E90
unsigned char LocString::EnsureResolved()
{
    if (unk0 == 0) {
        Resolve();
    }
    return hasText;
}
