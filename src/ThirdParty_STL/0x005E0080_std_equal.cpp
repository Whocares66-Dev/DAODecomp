#include <vector>
#include <algorithm>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class O> class Attribute { public: int unk00[10]; };
template<class T, class L, class S, class O> bool __cdecl operator==(const Attribute<T,L,S,O>&, const Attribute<T,L,S,O>&);
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;
typedef std::vector<AttrT>::const_iterator Iter;
// FUNCTION: 0x005E0080 std::_Equal
bool (*force_equal)(const AttrT*, const AttrT*, Iter, std::random_access_iterator_tag, std::_Range_checked_iterator_tag) = &std::_Equal<const AttrT*, Iter>;
