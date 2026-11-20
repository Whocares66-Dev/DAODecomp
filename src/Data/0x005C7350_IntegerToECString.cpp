#include <sstream>
namespace ECBase { class ECString { public: ECString* Assign(const wchar_t*); }; }
// FUNCTION: 0x005C7350
void IntegerToECString(int value, ECBase::ECString* out) {
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}
