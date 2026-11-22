#include <algorithm>
#include <utility>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class O> class Attribute { public: int unk00[10]; };
template<class T, class L, class S, class O> bool __cdecl operator==(const Attribute<T,L,S,O>&, const Attribute<T,L,S,O>&);
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;
// FUNCTION: 0x005DFEE0 std::_Mismatch<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*,SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> const*>
template std::pair<const AttrT*, const AttrT*> std::_Mismatch(const AttrT*, const AttrT*, const AttrT*, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
