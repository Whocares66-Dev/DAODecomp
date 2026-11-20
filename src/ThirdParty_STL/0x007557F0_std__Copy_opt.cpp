#include <stddef.h>
extern "C" int __cdecl memmove_s(void*, size_t, const void*, size_t);
namespace std {
template<class T>
T* __stdcall _Copy_opt(T* first, T* last, T* dest) {
    ptrdiff_t off = last - first;
    T* result = dest + off;
    if (off != 0)
        memmove_s(dest, off * sizeof(T), first, off * sizeof(T));
    return result;
}
}
// FUNCTION: 0x007557F0 std::_Copy_opt<unsigned int *,unsigned int *>
template unsigned int* __stdcall std::_Copy_opt<unsigned int>(unsigned int*, unsigned int*, unsigned int*);
