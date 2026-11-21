#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {

class NamedMemberLookup { public: static void* FindMember(void*, unsigned int); };
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
    virtual void* FindMember(unsigned int id);
    void* GetAddress_0xC();
};
}
// FUNCTION: 0x00408240
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int id)
{
    return SmartData::NamedMemberLookup::FindMember(GetAddress_0xC(), id);
}
