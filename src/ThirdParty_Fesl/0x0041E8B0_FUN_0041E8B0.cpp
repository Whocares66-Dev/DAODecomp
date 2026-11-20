#include <string.h>
struct FeslUnknown {
    virtual void vf0();
    int pad04;
    int unk08;
    char pad0C[0x84];
    char unk90[64];
    void FUN_0041E8B0(const char* text, int value);
};
// FUNCTION: 0x0041E8B0
void FeslUnknown::FUN_0041E8B0(const char* text, int value) {
    unk08 = value;
    char* dst = unk90;
    if (text == 0) {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}
