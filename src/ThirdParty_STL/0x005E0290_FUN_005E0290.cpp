#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
 virtual void OnNotify();
 virtual ~Attribute();
 Attribute();
 Attribute(const Attribute&);
 Attribute operator=(const Attribute&);
 char unk4[36];
 bool operator==(const Attribute&) const;
 bool operator<(const Attribute&) const;
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
// FUNCTION: 0x005E0290 std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::_Insert_n
template class std::vector<Attr>;




