#include <string.h>
extern char DAT_00C3EC58[];
namespace NXU {
class TiXmlString {
public:
    char* rep;
    TiXmlString() : rep(DAT_00C3EC58) {}
    unsigned size() const { return *(unsigned*)rep; }
    const char* c_str() const { return rep + 8; }
    ~TiXmlString();
    void reserve(unsigned);
    TiXmlString& append(const char*, unsigned);
};
}
namespace NXU { TiXmlString operator+(const TiXmlString&, const char*); }
// Constructs a string by appending a C string to an existing string.
// FUNCTION: 0x008DE080
NXU::TiXmlString NXU::operator+(const NXU::TiXmlString& a, const char* b)
{
    NXU::TiXmlString result;
    unsigned len = strlen(b);
    result.reserve(a.size() + len);
    result.append(a.c_str(), a.size());
    result.append(b, len);
    return result;
}


