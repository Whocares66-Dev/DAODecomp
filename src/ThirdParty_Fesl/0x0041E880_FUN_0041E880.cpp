#include <string.h>
struct FeslUnknown {
    virtual void vf0();
    int unk04;
    int pad08[18];
    char unk50[64];
    void FUN_0041E880(const char* text, int value);
};
// FUNCTION: 0x0041E880
void FeslUnknown::FUN_0041E880(const char* text, int value) {
    unk04 = value;
    char* dst = unk50;
    if (text == 0) {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}
