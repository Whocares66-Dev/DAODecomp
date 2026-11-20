#include <vector>
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> struct Attribute {
 int pad[2]; unsigned int unk8; unsigned char unkC;
 Attribute& operator=(const Attribute& other) {
  const unsigned char* a = &other ? &other.unkC : 0;
  unkC = *a;
  const int* b = &other ? (const int*)((const char*)&other + 4) : 0;
  unk8 = b[1];
  return *this;
 }
};
}
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x00631690 std::_Copy_backward_opt<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template Attr* std::_Copy_backward_opt(Attr*, Attr*, Attr*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
