#include <algorithm>
#include <string>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
struct TlkString { char a; int b; std::wstring text; char c,d,e; };
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage { int a,b; };
struct ObserverNotification {};
struct Padding { int pad; };
template<class T, class L, class S, class N> struct Attribute : Padding, S {
    T value;
    __forceinline Attribute& operator=(const Attribute& other) {
        const T* p = &other ? &other.value : 0;
        value = *p;
        const S* s = &other ? static_cast<const S*>(&other) : 0;
        this->b = s->b;
        return *this;
    }
};
}
typedef SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x006EE5D0 std::_Fill
template void std::_Fill<Attr*, Attr>(Attr*, Attr*, const Attr&);


