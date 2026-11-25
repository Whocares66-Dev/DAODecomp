#include <sstream>
#include "ECBase/ECString.h"

namespace SmartData {
template <class T> void __cdecl StringToValue(const ECBase::ECString& text, T* value);
}

// FUNCTION: 0x004A06C0
template <>
void __cdecl SmartData::StringToValue<short>(const ECBase::ECString& text, short* value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}
