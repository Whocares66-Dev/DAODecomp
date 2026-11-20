// Calls the wrapped object's virtual function when the wrapper is present.
// FUNCTION: 0x004325C0
void __fastcall FUN_004325C0(void** self, void*, int arg) {
    if (self[1]) {
        void* object = ((void**)self[1])[0x24 / 4];
        typedef void (__thiscall *Method)(void*, int, int, int, int);
        ((Method)(*(void***)object)[0x38 / 4])(object, 0, 0, arg, 0);
    }
}
