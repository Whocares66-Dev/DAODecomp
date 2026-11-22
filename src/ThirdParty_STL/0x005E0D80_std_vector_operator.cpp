#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
 virtual void OnNotify(); virtual ~Attribute(); int unk4[9];
 bool operator==(const Attribute&) const; bool operator<(const Attribute&) const;
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace std { template<> Attr* _Copy_opt<Attr*, Attr*, forward_iterator_tag>(Attr*, Attr*, Attr*, forward_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x005E0D80 std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=
template class std::vector<Attr>;
