#include <windows.h>
class GLock {
public:
    int unk0;
    int unk4;
    HANDLE volatile unk8;
    int unkC;
    int unk10;
    void FUN_0041A860(unsigned int spinCount);
    GLock(unsigned int spinCount);
};
// FUNCTION: 0x0041A8E0
GLock::GLock(unsigned int spinCount) {
    unk10 = 0;
    unk0 = 0;
    unk4 = 0;
    unk8 = 0;
    FUN_0041A860(spinCount);
}
