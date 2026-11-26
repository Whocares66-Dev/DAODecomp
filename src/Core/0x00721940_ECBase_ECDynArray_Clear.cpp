#include <vector>
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
// Isolate the legacy container declarations supplied by Observable.
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#include "SmartData/IAttribute.h"

namespace SmartData {





template<class T> class Storage {
public:
    Storage(const T& initial) : value(initial) {}
    T value;
};


}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;

namespace std {
template<> void vector<AttrBool>::resize(size_type count, AttrBool value);
}

// FUNCTION: 0x00721940
template<> void ECBase::ECDynArray<AttrBool>::Clear(bool freeStorage)
{
    if (freeStorage) {
        erase(begin(), end());
        std::vector<AttrBool>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}

