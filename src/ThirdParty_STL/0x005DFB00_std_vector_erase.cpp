#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void unk0();
    virtual ~Attribute();
    int pad[9];
    Attribute& operator=(const Attribute&);
    bool operator==(const Attribute&) const;
    bool operator<(const Attribute&) const;
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Attr;
namespace stdext { template<> Attr* unchecked_copy<Attr*, Attr*>(Attr*, Attr*, Attr*); }
// FUNCTION: 0x005DFB00 std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::erase
template class std::vector<Attr>;

