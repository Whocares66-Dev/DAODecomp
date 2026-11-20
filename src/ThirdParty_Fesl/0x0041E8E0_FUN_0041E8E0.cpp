#include <string.h>
struct FeslUnknown {
    virtual void vf0();
    int unk04;
    int unk08;
    int unk0C;
    char pad10[0xC0];
    char unkD0[64];
    void FUN_0041E8E0(const char* text, int value);
};
// FUNCTION: 0x0041E8E0
void FeslUnknown::FUN_0041E8E0(const char* text, int value) {
    unk0C = value;
    char* dst = unkD0;
    if (text == 0) {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}
