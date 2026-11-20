typedef void (__thiscall *Callback)(void*);
void __stdcall __ArrayUnwind(void*, unsigned, int, Callback);
#pragma optimize("s", on)
// FUNCTION: 0x008E6707
void __stdcall eh_vector_ctor(void* ptr, unsigned size, int count, Callback ctor, Callback dtor) {
    int success = 0;
    int i;
    __try {
        for (i = 0; i < count; ++i) {
            ctor(ptr);
            ptr = (char*)ptr + size;
        }
        success = 1;
    } __finally {
        if (!success) __ArrayUnwind(ptr, size, i, dtor);
    }
}
