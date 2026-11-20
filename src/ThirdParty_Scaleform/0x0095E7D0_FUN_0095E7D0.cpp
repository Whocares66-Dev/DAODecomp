typedef int (__thiscall *FindFn)(void*, int);
typedef void (__thiscall *GetFn)(void*, int, void*);
// Looks up an index and returns the negated second component.
// FUNCTION: 0x0095E7D0
unsigned short __fastcall FUN_0095E7D0(void* self, void*, int value) {
    void* object = *(void**)((char*)self + 0xc);
    int index = ((FindFn)(*(void***)object)[3])(object, value);
    if (index != -1) {
        struct { float x, y, z, w; } result;
        object = *(void**)((char*)self + 0xc);
        ((GetFn)(*(void***)object)[12])(object, index, &result);
        return (unsigned short)-result.y;
    }
    return 0;
}
