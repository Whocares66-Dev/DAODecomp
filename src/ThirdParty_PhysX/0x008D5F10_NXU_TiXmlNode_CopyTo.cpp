#include <string.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(strlen)

namespace NXU {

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
    const char* s = value.data();
    target->value.assign(s, (unsigned)strlen(s));
    target->userData = userData;
}
