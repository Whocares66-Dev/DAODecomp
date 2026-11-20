#include <string.h>
class FeslTextOwner {
public:
    int pad[0x49];
    void SetText(const char* s);
};
char* __cdecl strncpy(char* dst, const char* src, size_t count);
// FUNCTION: 0x004316E0
void FeslTextOwner::SetText(const char* s)
{
    char* dst = (char*)((int)this + 0x124);
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 4);
}
