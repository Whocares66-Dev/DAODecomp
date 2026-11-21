#include <vector>
#include <algorithm>
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
 struct Storage { int unk0, unk4; }; int unk0; Storage storage; short unkC; short unkE;
 Attribute& operator=(const Attribute& a) { unkC = (&a ? &a.unkC : 0)[0]; storage.unk4 = (&a ? &a.storage : 0)->unk4; return *this; }
};
template<class T, class L, class S, class N> bool operator==(const Attribute<T,L,S,N>&, const Attribute<T,L,S,N>&);
}
typedef SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> A;
typedef std::vector<A>::iterator Iter;
// FUNCTION: 0x006AD7D0 std::_Remove_copy
template Iter std::_Remove_copy(A*, A*, Iter, const A&, std::_Range_checked_iterator_tag);

