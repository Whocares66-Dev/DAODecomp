// Candidate for 0x00423E50 FUN_00423D60. Check: python tools/daocheck.py <this file>
// Copies a string of up to 32 chars into the object at +0x30; a null pointer clears the first byte.
#include <string.h>

// Stand-in for the unnamed owner class: only the text buffer at +0x30 matters here.
class FeslTextOwner {
public:
    int pad0[4];
    void SetText(const char* s);
};

char* __cdecl strncpy(char* dst, const char* src, size_t count);

// FUNCTION: 0x00423E50
void FeslTextOwner::SetText(const char* s)
{
    char* dst = (char*)((int)this + 0x30);
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}

