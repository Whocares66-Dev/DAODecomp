// Copies up to 32 chars into the object at +0x20; null clears its first byte.
#include <string.h>

class FeslTextOwner {
public:
    int pad0[8];
    void SetText(const char* s);
};

char* __cdecl strncpy(char* dst, const char* src, size_t count);

// FUNCTION: 0x00437560
void FeslTextOwner::SetText(const char* s)
{
    char* dst = (char*)((int)this + 0x20);
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}
