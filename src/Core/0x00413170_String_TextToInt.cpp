#include <sstream>
#include "ECBase/ECString.h"

class String {
public:
    static void TextToInt(const ECBase::ECString& text, int* value);
};

// FUNCTION: 0x00413170
void String::TextToInt(const ECBase::ECString& text, int* value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}
