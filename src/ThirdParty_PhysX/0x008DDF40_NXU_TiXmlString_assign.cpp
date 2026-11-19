// Candidate for 0x008DDF40 NXU::TiXmlString::assign.

void* __cdecl operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
void* __cdecl memmove(void* dst, const void* src, unsigned int count);

extern unsigned DAT_00c3ec58[];

namespace ECMemory {
void __cdecl Free(void* p);
}

namespace NXU {
class TiXmlString {
public:
    TiXmlString() : rep((char*)DAT_00c3ec58) {}
    ~TiXmlString() {
        if (rep != (char*)DAT_00c3ec58)
            ECMemory::Free(rep);
    }
    TiXmlString& assign(const char* s, unsigned n);
    char* rep;
};
}

// FUNCTION: 0x008DDF40
NXU::TiXmlString& NXU::TiXmlString::assign(const char* str, unsigned len)
{
    unsigned cap = *(unsigned*)(rep + 4);
    if (len > cap || cap > 3 * len + 0x18) {
        TiXmlString tmp;
        unsigned* p = (unsigned*)tmp.rep;
        if (len != 0) {
            p = new unsigned[(len + 0xf) >> 2];
            p[0] = len;
            ((char*)p)[len + 8] = 0;
            p[1] = len;
        }
        memcpy(p + 2, str, len);
        char* old = rep;
        rep = (char*)p;
        tmp.rep = old;
    } else {
        memmove(rep + 8, str, len);
        *(unsigned*)rep = len;
        rep[len + 8] = 0;
    }
    return *this;
}
