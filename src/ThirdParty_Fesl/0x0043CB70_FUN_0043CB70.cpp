#include <new>
struct FeslAllocator { void FUN_0041CE70(const FeslAllocator*); char c; };
namespace Fesl {
class FeslDateTime {
public:
 FeslDateTime* FUN_0043C3A0(const FeslDateTime&);
 char data[0x78];
};
}
struct FeslBuffer {
    char* begin; char* current; char* end;
    FeslAllocator alloc;
    void FUN_00433270(const char*, const char*);
};
struct FeslStringElem {
    FeslBuffer buf;
    Fesl::FeslDateTime date;
};

// Uninitialized copy of a range of string+date elements (0x88 bytes each) to dest.
// FUNCTION: 0x0043CB70
FeslStringElem** FUN_0043CB70(FeslStringElem** out, FeslStringElem* first, FeslStringElem* last, FeslStringElem* dest) {
    *out = dest;
    for (; first != last; ++first) {
        FeslStringElem* p = *out;
        if (p != 0) {
            p->buf.begin = 0; p->buf.current = 0; p->buf.end = 0;
            p->buf.alloc.FUN_0041CE70(&first->buf.alloc);
            p->buf.FUN_00433270(first->buf.begin, first->buf.current);
            p->date.FUN_0043C3A0(first->date);
        }
        *out = *out + 1;
    }
    return out;
}
