#include <string.h>
namespace GMemory { void __stdcall Free(void*); }
struct Context {
    void **data; unsigned size; unsigned capacity;
    char pad[0xb4];
    void FUN_009B0530(void*);
    void FUN_009B27E0(unsigned index, unsigned count);
};
// Removes a range of pointers and releases the array when emptied.
// FUNCTION: 0x009B27E0
void Context::FUN_009B27E0(unsigned index, unsigned count) {
    unsigned i = 0, pos = index;
    while (i < count && this && pos < size && (int)pos >= 0) {
        ((Context*)((char*)this + 0xc0))->FUN_009B0530(data[pos]);
        if (pos < size) ++pos;
        ++i;
    }
    if (size == count) {
        unsigned cap = capacity;
        size = 0;
        unsigned flags = cap >> 30;
        unsigned high = (unsigned char)(flags >> 1);
        if (!flags || (!(high & 1) || !((cap & 0x3fffffff) > 0)) && !(flags & 1)) {
            capacity = cap & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
    } else {
        memmove(data + index, data + index + count, (size - index - count) * 4);
        size -= count;
    }
}



