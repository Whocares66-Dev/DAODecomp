#include <sstream>
#include "ECBase/ECString.h"

class String {
public:
    static void ToFloat(const ECBase::ECString& text, float* value);
};

// FUNCTION: 0x00458470
void String::ToFloat(const ECBase::ECString& text, float* value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}
