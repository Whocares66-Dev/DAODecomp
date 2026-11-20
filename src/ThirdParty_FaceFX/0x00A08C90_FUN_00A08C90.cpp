#include <string.h>
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct FaceText { char* data; unsigned int capacity; unsigned int length; FaceText& FUN_00A08C90(const FaceText& src); };
// Copies the source buffer and appends its terminator.
// FUNCTION: 0x00A08C90
FaceText& FaceText::FUN_00A08C90(const FaceText& src) {
    unsigned int n = src.length;
    char* p;
    if (n == 0) p = 0;
    else {
        ++n;
        if (n == 0) p = 0;
        else p = (char*)OC3Ent::Face::FxAlloc(n);
    }
    data = p; capacity = n; length = 0;
    memcpy(data, src.data, src.length);
    length = src.length;
    if (length) data[length] = 0;
    return *this;
}

