#include <string.h>
class FeslTextOwner {
public:
    int pad0[14];
    void SetText(const char* s);
};
char* __cdecl strncpy(char* dst, const char* src, size_t count);
// FUNCTION: 0x00423E00
void FeslTextOwner::SetText(const char* s)
{
    char* dst = (char*)((int)this + 0x38);
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 0x20);
}
