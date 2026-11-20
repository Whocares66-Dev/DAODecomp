#include <windows.h>
class GLock {
public:
    int pad0[2];
    HANDLE volatile unk8;
    ~GLock();
};
// FUNCTION: 0x0041A840
GLock::~GLock() {
    if (unk8) CloseHandle(unk8);
}
