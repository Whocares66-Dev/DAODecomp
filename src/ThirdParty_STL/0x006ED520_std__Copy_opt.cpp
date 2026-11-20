#include <algorithm>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >& basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::operator=(const basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >&); }
struct TlkString { char a; int b; std::wstring text; char c,d,e; };
namespace SmartData {
struct NoMemberLookup { int a,b; };
struct InternalStorage { TlkString value; };
struct ObserverNotification { int a; };
template<class T, class L, class S, class N> struct Attribute : N, L, S {
    Attribute& operator=(const Attribute& other) { S::value = static_cast<const S*>(&other)->value; L::b = static_cast<const L*>(&other)->b; return *this; }
};
}
typedef SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Attr;
// FUNCTION: 0x006ED520 std::_Copy_opt
template Attr* std::_Copy_opt(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
