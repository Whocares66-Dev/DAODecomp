// Copies up to 8 characters into the object's text field; null clears its first byte.
#include <string.h>

class FeslTextOwner {
public:
    int pad0[12];
    void SetText(const char* s);
};

char* __cdecl strncpy(char* dst, const char* src, size_t count);

// FUNCTION: 0x00423DD0
void FeslTextOwner::SetText(const char* s)
{
    char* dst = (char*)((int)this + 0x30);
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 8);
}
