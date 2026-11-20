#include <sstream>

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace SmartData {
// FUNCTION: 0x00489460
void __cdecl ConvertBoolToString(const unsigned char* value, ECBase::ECString* outString)
{
    std::wstringstream ss;
    ss << (long)*value;
    outString->Assign(ss.str().c_str());
}
}
