#include <sstream>

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace SmartData {
template<class T> void ValueToString(T* value, ECBase::ECString* outString);
}

// FUNCTION: 0x004A0770
template<>
void SmartData::ValueToString<short>(short* value, ECBase::ECString* outString) {
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}
