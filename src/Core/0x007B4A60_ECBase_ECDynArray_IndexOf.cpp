#include <vector>
#include <algorithm>
namespace SmartData {
struct NoMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T, class L, class S, class N> struct Attribute { int unk0, unk4, unk8, unkC; bool operator==(const Attribute&) const; };
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> { public: int IndexOf(T* value); };
}
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x007B4A60
int ECBase::ECDynArray<Attr>::IndexOf(Attr* value) {
 std::vector<Attr>::iterator it = std::find(begin(), end(), *value);
 if (it == end()) return -1;
 return it - begin();
}
