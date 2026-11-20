#include <string.h>
struct {
    char pad[16];
    int unk10;
    char* unk14;
    int unk18;
    // Compares the string and two fields of two objects.
    // FUNCTION: 0x0095EAF0
    __declspec(noinline) int FUN_0095EAF0(const void* p) {
        const char* other = (const char*)p;
        return strcmp(unk14 + 12, *(char* const*)(other + 0x14) + 12) == 0 && unk10 == *(const int*)(other + 0x10) && unk18 == *(const int*)(other + 0x18);
    }
} object;
int use_function(const void* p) { return object.FUN_0095EAF0(p); }
