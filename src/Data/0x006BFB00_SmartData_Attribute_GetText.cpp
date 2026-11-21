#include <sstream>

// The game uses an out-of-line default constructor for its wide strings.
namespace std {
template<> basic_string<wchar_t>::basic_string();
}

namespace GUI { class DragData; }

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString* Assign(const wchar_t*);
    static void __cdecl AssignInt(int, ECString*);
};
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual ECBase::ECString GetText();

    __declspec(noinline) T Get() const { return value; }

    int unk4, unk8;
    T value;
};
}

void ECBase::ECString::AssignInt(int value, ECString* out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}

// FUNCTION: 0x006BFB00
template<> ECBase::ECString SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
