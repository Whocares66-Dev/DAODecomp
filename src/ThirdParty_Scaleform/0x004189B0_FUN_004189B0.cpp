#include <windows.h>
class GWaitable {
public:
    class HandlerArray {
    public:
        LONG refs;
        void CallWaitHandlers();
        void Release();
    };
    int pad[4];
    HandlerArray* handlers;
};
class FUN_004181F0_Class {
public:
    HANDLE unk0;
    char unk4;
    char pad5[3];
    int unk8;
    void FUN_004189B0(GWaitable*);
};
// Releases the handle and invokes wait handlers when the count reaches zero.
// FUNCTION: 0x004189B0
void FUN_004181F0_Class::FUN_004189B0(GWaitable* waitable) {
    --unk8;
    int count = unk8;
    GWaitable::HandlerArray* array = waitable->handlers;
    GWaitable::HandlerArray* held = 0;
    if (array) {
        InterlockedExchangeAdd(&array->refs, 1);
        held = array;
    }
    BOOL result;
    if (unk4) result = ReleaseMutex(unk0);
    else result = ReleaseSemaphore(unk0, 1, 0);
    if (result && count == 0 && held) held->CallWaitHandlers();
    if (held) held->Release();
}
