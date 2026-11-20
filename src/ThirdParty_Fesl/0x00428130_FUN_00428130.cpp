#include <string.h>

// Stores a 64-byte string at +0x90 and an int at +0x110.
class FeslHolder {
public:
    void FUN_00428130(const char* src, int value);

    char pad0[0x90];
    char text90[0x80];
    int value110;
};

char* __cdecl strncpy(char* dst, const char* src, size_t count);

// FUNCTION: 0x00428130
void FeslHolder::FUN_00428130(const char* src, int value) {
    strncpy((char*)this + 0x90, src, 0x40);
    this->value110 = value;
}
