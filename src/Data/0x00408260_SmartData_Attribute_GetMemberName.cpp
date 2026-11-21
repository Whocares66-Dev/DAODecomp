#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template <class K, class V, class P>
class ECHashMap {};
template <class K>
class ECHashParams {};
}

namespace SmartData {

class NamedMemberLookup {
public:
    void* GetMemberName(void* unused, unsigned int id);
};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void* GetMemberName(unsigned int key);
    int pad[2];
    L lookup;
};
}



// FUNCTION: 0x00408260
template <>
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
