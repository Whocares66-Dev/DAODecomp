#include <string.h>

extern int DAT_00c3ec58;

void __cdecl operator_delete(void* p);

namespace NXU {
class TiXmlString {
public:
    typedef unsigned int size_type;

    TiXmlString() : rep(reinterpret_cast<char*>(&DAT_00c3ec58)) {}

    ~TiXmlString() {
        if (rep != reinterpret_cast<char*>(&DAT_00c3ec58)) {
            operator_delete(rep);
        }
    }

    size_type length() const { return reinterpret_cast<size_type*>(rep)[0]; }
    size_type capacity() const { return reinterpret_cast<size_type*>(rep)[1]; }
    char* data() const { return rep + 8; }

    void FUN_008D5E60(size_type sz, size_type cap);

    void reserve(size_type cap); void swap(TiXmlString& other) { char* p = rep; rep = other.rep; other.rep = p; }

    char* rep;
};

}
using NXU::TiXmlString;
__declspec(noinline) void TiXmlString::FUN_008D5E60(size_type sz, size_type cap) {
    if (cap) {
        unsigned* p = new unsigned[(cap + 15) / 4];
        rep = (char*)p;
        p[0] = sz;
        p[1] = cap;
        rep[sz + 8] = 0;
    } else rep = (char*)&DAT_00c3ec58;
}
// FUNCTION: 0x008DDEA0
void TiXmlString::reserve(size_type cap) {
    if (cap > capacity()) {
        TiXmlString tmp;
        tmp.FUN_008D5E60(length(), cap);
        memcpy(tmp.data(), data(), length());
        swap(tmp);
    }
}





