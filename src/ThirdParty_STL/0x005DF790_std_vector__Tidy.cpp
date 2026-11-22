#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void Notify();
    virtual ~Attribute();
    int pad[9];
};
}
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;
// FUNCTION: 0x005DF790 std::vector<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::_Tidy
template class std::vector<Elem>;
