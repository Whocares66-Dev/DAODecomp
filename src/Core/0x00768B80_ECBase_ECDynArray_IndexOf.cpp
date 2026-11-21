#include <vector>
#include <algorithm>
namespace SmartData {
struct NoMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T,class L,class S,class N> struct Attribute { int unk0,unk4,unk8,unkC; bool operator==(const Attribute&) const; };
}
namespace ECBase {
template<class T> class ECDynArray { public: int IndexOf(T* value); int unk0; T* first; T* last; T* end; };
}
typedef SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> Elem;
// FUNCTION: 0x00768B80
int ECBase::ECDynArray<Elem>::IndexOf(Elem* value) {
 std::vector<Elem>* v = reinterpret_cast<std::vector<Elem>*>(this);
 std::vector<Elem>::iterator it = std::find(v->begin(), v->end(), *value);
 if (it == v->end()) return -1;
 return it - v->begin();
}
