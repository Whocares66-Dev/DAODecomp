#include "SmartData/Attribute.h"
namespace ECBase {
class Guard {
public:
    Guard() {}
    ~Guard();
    int pad;
};
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    int pad0;
    int unk4;
    int unk8;
    int unkC;
    Guard guard;
};
}

// FUNCTION: 0x006B3E80
template<class T> ECBase::ECDynArray<T>::ECDynArray(unsigned int count)
    : unk4(0), unk8(0), unkC(0), guard()
{
    if (count > 0) {
        ((std::vector<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)this)->resize(count, 0);
    }
}

template ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::ECDynArray(unsigned int count);
