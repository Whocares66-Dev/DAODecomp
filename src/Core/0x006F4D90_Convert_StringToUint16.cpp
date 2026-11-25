#include <sstream>
#include "ECBase/ECString.h"

namespace Convert {
void StringToUint16(const ECBase::ECString& text, unsigned short* value);
}

// FUNCTION: 0x006F4D90
void Convert::StringToUint16(const ECBase::ECString& text, unsigned short* value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}
