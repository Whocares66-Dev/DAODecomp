#include "SmartData/Attribute.h"
#include <vector>

namespace ECBase { class ECString; }


namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void resize(unsigned int n);
    void Clear(bool freeMemory);
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrT;

// FUNCTION: 0x005E35D0
void ECBase::ECDynArray<AttrT>::Clear(bool freeMemory)
{
    if (freeMemory) {
        erase(begin(), end());
        std::vector<AttrT> tmp;
        tmp.swap(*this);
        return;
    }
    if (!empty()) {
        resize(0);
    }
}
