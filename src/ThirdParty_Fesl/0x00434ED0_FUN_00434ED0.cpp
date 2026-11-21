#include <string.h>
namespace std { template<class T> struct allocator { T* FUN_0041CE80(unsigned, int); void FUN_0041CEC0(void*, int); }; }

__forceinline int* Copy(int *first, int *last, int *dest) {
    int n = last - first;
    return (int*)memmove(dest, first, (char*)last - (char*)first) + n;
}
__forceinline void CopyBackward(int *first, int *last, int *dest) {
    int n = last - first;
    memmove(dest - n, first, (char*)last - (char*)first);
}
// Inserts an element into a four-byte element array, growing its storage when full.
// FUNCTION: 0x00434ED0
void __fastcall FUN_00434ED0(int **v, void*, int *pos, int *value)
{
    int *last = v[1];
    if (last != v[2]) {
        int *src = value;
        if (value >= pos && value < last) src = value + 1;
        if (last) *last = last[-1];
        CopyBackward(pos, v[1] - 1, v[1]);
        *pos = *src;
        ++v[1];
    } else {
        int n = last - v[0];
        n = n ? n * 2 : 1;
        int *p = n ? (int*)((std::allocator<int>*)(v + 3))->FUN_0041CE80(n * 4, 0) : 0;
        int *q = Copy(v[0], pos, p);
        if (q) *q = *value;
        int *end = Copy(pos, v[1], q + 1);
        if (v[0]) ((std::allocator<int>*)(v + 3))->FUN_0041CEC0(v[0], (v[2] - v[0]) * 4);
        v[0] = p; v[1] = end; v[2] = p + n;
    }
}

