#include <algorithm>
#include <string>
namespace ECBase { class ECString : public std::wstring {}; }
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public:
    void* unk0;
    void* unk4;
    int unk8;
    T value;
    #pragma inline_depth(0)
    __forceinline Attribute& operator=(const Attribute& other) {
        const Attribute* p = &other;
        value.std::wstring::operator=(p ? p->value : *(const std::wstring*)0);
        const int* q = p ? (const int*)((const char*)p + 4) : 0;
        unk8 = q[1];
        return *this;
    }
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x005DF080 std::_Copy_opt
template Attr* std::_Copy_opt(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

