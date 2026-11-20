#include <windows.h>
class GLock {
public:
    void Lock();
    void Unlock();
    HANDLE* FUN_004183D0();
    void FUN_00418540();
};
// Signals the event returned while holding the lock.
// FUNCTION: 0x00418540
void GLock::FUN_00418540() {
    Lock();
    HANDLE* event = FUN_004183D0();
    if (event) SetEvent(*event);
    Unlock();
}
