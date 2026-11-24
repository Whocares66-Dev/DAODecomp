#include <string.h>
static struct {
    int* first; int* last; int* end;
    struct { void* FUN_0041CE80(unsigned, int); void FUN_0041CEC0(void*, int); } allocator;
    // Reallocates the array when its capacity is too small.
    // FUNCTION: 0x00434E40
    __declspec(noinline) void FUN_00434E40(unsigned n) {
        int* old = first;
        if (n > (unsigned)(end - old)) {
            int* oldLast = last;
            int* p = n ? (int*)allocator.FUN_0041CE80(n * 4, 0) : 0;
            memmove(p, old, (char*)oldLast - (char*)old);
            if (first) allocator.FUN_0041CEC0(first, (end - first) * 4);
            int size = last - first;
            first = p;
            last = p + size;
            end = p + n;
        }
    }
} object;
void emit(unsigned n) { object.FUN_00434E40(n); }
