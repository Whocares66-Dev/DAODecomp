#include <windows.h>
class GAcquireInterface {
public:
    virtual ~GAcquireInterface() {}
    void FUN_004181B0();
};
// Closes the handle and destroys the acquisition interface at offset 0xc.
// FUNCTION: 0x004181B0
void GAcquireInterface::FUN_004181B0() {
    CloseHandle(*(HANDLE*)this);
    ((GAcquireInterface*)((char*)this + 0xc))->GAcquireInterface::~GAcquireInterface();
}
