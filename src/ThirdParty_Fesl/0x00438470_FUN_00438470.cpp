#include <string.h>
struct __single_inheritance CallbackTarget;
typedef void (CallbackTarget::*Method)(int, int);
void FUN_00437B40();
struct MethodStorage {
    int pad0[2]; int data[4];
    __forceinline MethodStorage(Method member) {
        memset(data + 1, 0, sizeof(data) - sizeof(data[0]));
        memcpy(data, &member, sizeof(member));
    }
};
struct Callback {
    void (*fn)(); CallbackTarget* object; int data[4];
    __forceinline Callback(CallbackTarget* target, Method member) {
        object = target;
        *(volatile int*)data = 0;
        MethodStorage storage(member);
        memcpy(data, storage.data, sizeof(data));
        fn = FUN_00437B40;
    }
};
struct FeslInterface { virtual void vf0(); virtual void vf4(); virtual void vf8(int, const Callback&, int, int); };
// Forwards arguments and a bound two-argument callback to virtual slot 2.
// FUNCTION: 0x00438470
void __fastcall FUN_00438470(FeslInterface* self, void*, int a, CallbackTarget* b, Method c, int d, int e) {
    self->vf8(a, Callback(b, c), d, e);
}


