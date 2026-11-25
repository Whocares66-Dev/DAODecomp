#include "ECBase/ECString.h"
#include <sstream>

namespace Convert {
void Uint16ToString(unsigned short* value, ECBase::ECString* outString);
}

// FUNCTION: 0x006F4E40
void Convert::Uint16ToString(unsigned short* value, ECBase::ECString* outString) {
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}
