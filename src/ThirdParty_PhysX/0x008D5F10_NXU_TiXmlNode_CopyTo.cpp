#include <string.h>
#pragma intrinsic(strlen)

namespace NXU {

class TiXmlString {
public:
    void assign(const char* s, unsigned n);
    __forceinline const char* c_str() const { return (const char*)rep_ + 8; }
    void* rep_;
};

class TiXmlNode {
public:
    void CopyTo(TiXmlNode* target) const;
    char pad0[0xc];
    int userData;
    char pad1[0x20 - 0x10];
    TiXmlString value;
};

}

// FUNCTION: 0x008D5F10
void NXU::TiXmlNode::CopyTo(TiXmlNode* target) const {
    const char* s = value.c_str();
    target->value.assign(s, (unsigned)strlen(s));
    target->userData = userData;
}
