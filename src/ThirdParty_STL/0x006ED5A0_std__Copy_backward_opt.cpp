#include <algorithm>
#include <string>
template<> std::wstring& std::wstring::operator=(const std::wstring&);

class TlkString {
public:
    char a; int b; std::wstring text; char c,d,e;
};
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    int a, b, c; T value;
    Attribute& operator=(const Attribute& rhs) {
        value = (&rhs ? &rhs.value : 0)[0];
        c = (&rhs ? &rhs.b : 0)[1];
        return *this;
    }
};
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x006ED5A0 std::_Copy_backward_opt
template Attr* std::_Copy_backward_opt(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

