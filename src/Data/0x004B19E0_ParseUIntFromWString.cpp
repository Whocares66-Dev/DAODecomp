#include <sstream>
#include "ECBase/ECString.h"



// FUNCTION: 0x004B19E0
void ParseUIntFromWString(const ECBase::ECString& text, unsigned int* value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}
