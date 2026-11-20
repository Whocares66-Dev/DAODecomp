#include <windows.h>
class GLock {
public:
    void Lock();
    void Unlock();
    HANDLE* FUN_004183D0();
    void FUN_00418570();
};
// Signals each pending event while holding the lock.
// FUNCTION: 0x00418570
void GLock::FUN_00418570() {
    Lock();
    HANDLE* event = FUN_004183D0();
    while (event) {
        SetEvent(*event);
        event = FUN_004183D0();
    }
    Unlock();
}
