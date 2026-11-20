#include <string.h>

struct FeslStorage {
    char* begin;
    char* end;
    void FUN_00425AB0(char*, char*);
    FeslStorage* FUN_0042A250(char*, char*);
};

__forceinline void eraseRange(FeslStorage* s, char* dst, char* first, char* last) {
    if (dst != first) {
        memmove(dst, first, last - first + 1);
        s->end += dst - first;
    }
}

// Copies the input range into the existing buffer and adjusts its end.
// FUNCTION: 0x0042A250
FeslStorage* FeslStorage::FUN_0042A250(char* first, char* last) {
    unsigned count = last - first;
    if (count <= (unsigned)(end - begin)) {
        memmove(begin, first, count);
        char* oldEnd = end;
        char* dst = begin + count;
        eraseRange(this, dst, oldEnd, end);
    } else {
        memmove(begin, first, end - begin);
        FUN_00425AB0(first + (end - begin), last);
    }
    return this;
}




