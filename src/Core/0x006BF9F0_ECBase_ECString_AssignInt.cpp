#include <sstream>
namespace ECBase { class ECString { public: ECString* Assign(const wchar_t*); static void __cdecl AssignInt(int, ECString*); }; }
// FUNCTION: 0x006BF9F0
void __cdecl ECBase::ECString::AssignInt(int value, ECString* out) {
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}
