#include <string.h>
#include <stddef.h>
struct FeslStringOwner {
    int pad[26];
    char value[16];
    void Set(const char* text);
};
// FUNCTION: 0x00423D40
void FeslStringOwner::Set(const char* text) {
    char* dst = value;
    if (!text) {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x10);
}
