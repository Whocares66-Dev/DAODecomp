#include <string.h>

namespace NXU {
class TiXmlString {
public:
    TiXmlString() : rep(nullrep_) {}
    ~TiXmlString();
    void reserve(unsigned n);
    TiXmlString& append(const char* str, unsigned len);
    unsigned length() const { return *(unsigned*)rep; }
    const char* c_str() const { return rep + 8; }
    char* rep;
    static char nullrep_[];
};
}

// operator+(const char*, const TiXmlString&)
// FUNCTION: 0x008DE120
NXU::TiXmlString operator+(const char* a, const NXU::TiXmlString& b)
{
    NXU::TiXmlString tmp;
    unsigned n = (unsigned)strlen(a);
    tmp.reserve(b.length() + n);
    tmp.append(a, n);
    tmp.append(b.c_str(), b.length());
    return tmp;
}
