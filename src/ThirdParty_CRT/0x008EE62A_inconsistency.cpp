#pragma optimize("s", on)
typedef void (__cdecl *Handler)();
extern void* DAT_00C3EF4C;
extern "C" void* __cdecl _decode_pointer(void*);
extern "C" __declspec(noreturn) void __cdecl terminate();
// FUNCTION: 0x008EE62A
void __cdecl _inconsistency() {
    Handler handler = (Handler)_decode_pointer(DAT_00C3EF4C);
    if (handler) {
        __try { handler(); }
        __except (1) { }
    }
    terminate();
}


