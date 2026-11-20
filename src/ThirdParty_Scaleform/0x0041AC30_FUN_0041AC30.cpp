typedef void (__thiscall *Callback)(void*, int);
struct Dispatch { Callback *vtable; };
__forceinline void invoke(Dispatch* p, int value, bool flag) {
    if (!flag) p->vtable[2](p, value);
    else p->vtable[6](p, value);
}
// Dispatches the adjusted value through one of two virtual slots.
// FUNCTION: 0x0041AC30
void __fastcall FUN_0041AC30(void* self, void*, int value, bool flag) {
    value -= 8; invoke(*(Dispatch**)((char*)self + 0x508), value, flag);
}

