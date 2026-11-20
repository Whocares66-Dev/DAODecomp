#include <windows.h>
typedef void (__thiscall *Ctor)(void*, void*);
typedef void (__thiscall *Dtor)(void*);
void __stdcall __ArrayUnwind(void*, unsigned, int, Dtor);
#pragma optimize("s", on)

// FUNCTION: 0x008EA0CF
void __stdcall __ehvec_copy_ctor(char* dest, char* src, unsigned size, int count, Ctor ctor, Dtor dtor) {
    int success = 0; int i;
    __try {
        for (i = 0; i < count; ++i) {
            ctor(dest, src);
            dest += size;
            src += size;
        }
        success = true;
    } __finally {
        if (!success) __ArrayUnwind(dest, size, i, dtor);
    }
}



